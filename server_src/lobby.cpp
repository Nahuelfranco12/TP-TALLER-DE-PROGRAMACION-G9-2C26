#include "lobby.h"

#include <algorithm>
#include <cctype>
#include <iostream>
#include <memory>
#include <string>
#include <toml++/toml.hpp>
#include <utility>

#include "persistencia/archivo_partida.h"
#include "persistencia/constantes_persistencia.h"

Lobby::Lobby(const std::filesystem::path &maps_directory)
    : maps_directory(maps_directory), maps(load_maps(maps_directory)) {}

std::vector<MapInfoDto>
Lobby::load_maps(const std::filesystem::path &maps_directory) {
  std::vector<MapInfoDto> maps;
  std::error_code error;
  std::filesystem::directory_iterator entries(maps_directory, error);
  if (error) {
    std::cerr << "No se pudo leer la carpeta de mapas '"
              << maps_directory.string() << "': " << error.message() << '\n';
    return maps;
  }

  for (const auto &entry : entries) {
    if (!entry.is_regular_file(error) || entry.path().extension() != ".toml")
      continue;

    try {
      toml::table document = toml::parse_file(entry.path().string());
      std::optional<std::string> name = document["nombre"].value<std::string>();
      if (!name || name->empty())
        throw std::runtime_error("falta el campo nombre");

      maps.push_back(MapInfoDto{
          *name, (std::filesystem::path("maps") / entry.path().filename())
                     .generic_string()});
    } catch (const std::exception &exception) {
      //--suppress=useStlAlgorithm
      std::cerr << "Se omite el mapa '" << entry.path().string()
                << "': " << exception.what() << '\n';
    }
  }

  std::sort(maps.begin(), maps.end(),
            [](const MapInfoDto &left, const MapInfoDto &right) {
              return left.path < right.path;
            });
  return maps;
}

std::string Lobby::create_match(const std::string &name,
                                const std::string &map_path) {
  std::lock_guard<std::mutex> lock(mutex);
  this->maps = load_maps(this->maps_directory);
  auto selected_map = std::find_if(
      maps.begin(), maps.end(),
      [&map_path](const MapInfoDto &map) { return map.path == map_path; });
  if (selected_map == maps.end())
    return {};

  std::string code = generate_code();
  std::string folder = carpetaDePartida(code);
  PartidaGuardada initial_save;
  initial_save.nombre = name;
  initial_save.codigo = code;
  initial_save.dia = DIA_INICIAL_PARTIDA;
  try {
    copiarMapa(selected_map->path, folder);
    escribirPartida(initial_save, folder);
    auto match = std::make_unique<Match>(rutaMapaGuardado(folder),
                                         std::move(initial_save), false);
    matches.emplace(code, std::move(match));
  } catch (const std::exception &exception) {
    std::cerr << "No se pudo crear la partida con el mapa '" << map_path
              << "': " << exception.what() << '\n';
    std::error_code error;
    std::filesystem::remove_all(folder, error);
    return {};
  }
  return code;
}

bool Lobby::resume_match(const std::string &code) {
  if (!is_valid_code(code))
    return false;
  std::lock_guard<std::mutex> lock(mutex);
  if (matches.count(code) != 0)
    return true;

  std::string folder = carpetaDePartida(code);
  try {
    PartidaGuardada saved = cargarPartida(folder);
    auto match = std::make_unique<Match>(rutaMapaGuardado(folder),
                                         std::move(saved), true);
    matches.emplace(code, std::move(match));
  } catch (const std::exception &exception) {
    std::cerr << "No se pudo retomar la partida '" << code
              << "': " << exception.what() << '\n';
    return false;
  }
  return true;
}

bool Lobby::is_valid_code(const std::string &code) {
  if (code.empty())
    return false;
  // cppcheck-suppress useStlAlgorithm
  for (char character : code) {
    if (!std::isalnum(static_cast<unsigned char>(character)))
      return false;
  }
  return true;
}

std::vector<MatchInfoDto> Lobby::list_matches() {
  std::lock_guard<std::mutex> lock(mutex);
  std::vector<MatchInfoDto> matches_info;
  for (const auto &[code, match] : matches) {
    matches_info.push_back(
        MatchInfoDto{code, match->get_name(), match->player_count()});
  }
  return matches_info;
}

std::vector<MapInfoDto> Lobby::list_maps() {
  std::lock_guard<std::mutex> lock(mutex);
  this->maps = load_maps(this->maps_directory);
  return maps;
}

std::vector<SavedMatchInfoDto>
Lobby::list_saved_matches(const std::string &player_name) {
  std::vector<SavedMatchInfoDto> saved_matches;
  for (const PartidaGuardada &partida : listarPartidas()) {
    if (partida.nombre.empty() || partida.codigo.empty())
      continue;
    SavedMatchInfoDto info;
    info.code = partida.codigo;
    info.name = partida.nombre;
    info.day = static_cast<int>(partida.dia);
    info.multiplayer = partida.multiplayer;
    for (const JugadorGuardado &jugador : partida.jugadores) {
      if (jugador.nombre.empty() || jugador.nombre != player_name)
        continue;
      SavedCharacterDto character;
      character.name = jugador.nombre;
      character.outfit.hat = static_cast<PlayerHatsDto>(jugador.outfit.gorro);
      character.outfit.hair = static_cast<PlayerHairsDto>(jugador.outfit.pelo);
      character.outfit.tshirt =
          static_cast<PlayerTShirtsDto>(jugador.outfit.remera);
      character.outfit.pants =
          static_cast<PlayerPantsDto>(jugador.outfit.pantalon);
      info.characters.push_back(std::move(character));
    }
    if (info.characters.empty())
      continue;
    saved_matches.push_back(std::move(info));
  }
  return saved_matches;
}

Match *Lobby::join_match(const std::string &code, int client_id,
                         Queue<WorldState> &to_send_queue) {
  std::lock_guard<std::mutex> lock(mutex);
  auto map_iterator = matches.find(code);
  if (map_iterator == matches.end())
    return nullptr;
  Match *match = map_iterator->second.get();
  if (!match->join(client_id, to_send_queue))
    return nullptr;
  return match;
}

std::string Lobby::generate_code() {
  static constexpr char LETTERS[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
  std::uniform_int_distribution<int> letter(0, 25);
  std::uniform_int_distribution<int> digit(0, 9);
  while (true) {
    std::string code;
    for (int i = 0; i < 4; ++i)
      code += LETTERS[letter(rng)];
    for (int i = 0; i < 2; ++i)
      code += static_cast<char>('0' + digit(rng));
    std::error_code error;
    if (matches.count(code) == 0 &&
        !std::filesystem::exists(carpetaDePartida(code), error))
      return code;
  }
}
