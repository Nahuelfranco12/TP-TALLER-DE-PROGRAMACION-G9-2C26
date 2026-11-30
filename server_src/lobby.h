#ifndef LOBBY_H
#define LOBBY_H

#include <filesystem>
#include <map>
#include <memory>
#include <mutex>
#include <random>
#include <string>
#include <vector>

#include "../common_src/game_dtos.h"
#include "../common_src/queue.h"

#include "match.h"

class Lobby {
private:
  std::mutex mutex;
  std::map<std::string, std::unique_ptr<Match>> matches;
  std::filesystem::path maps_directory;
  std::vector<MapInfoDto> maps;
  std::mt19937 rng{std::random_device{}()};
  std::string generate_code();
  static bool is_valid_code(const std::string &code);
  static std::vector<MapInfoDto>
  load_maps(const std::filesystem::path &maps_directory);

public:
  explicit Lobby(const std::filesystem::path &maps_directory = "maps");

  std::string create_match(const std::string &name,
                           const std::string &map_path);
  bool resume_match(const std::string &code);
  std::vector<MatchInfoDto> list_matches();
  std::vector<MapInfoDto> list_maps();
  std::vector<SavedMatchInfoDto> static list_saved_matches(
      const std::string &player_name);
  Match *join_match(const std::string &code, int client_id,
                    Queue<WorldState> &to_send_queue);
};

#endif
