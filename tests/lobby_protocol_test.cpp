#include "gtest/gtest.h"

#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

#include <cstdint>
#include <exception>
#include <stdexcept>
#include <string>
#include <thread>
#include <utility>
#include <vector>

#include "client_src/client_protocol.h"
#include "common_src/socket.h"
#include "server_src/server_protocol.h"

namespace {

uint16_t find_available_port() {
  int fd = ::socket(AF_INET, SOCK_STREAM, 0);
  if (fd == -1)
    throw std::runtime_error("No se pudo crear socket para el test");

  sockaddr_in address{};
  address.sin_family = AF_INET;
  address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
  address.sin_port = 0;
  if (::bind(fd, reinterpret_cast<sockaddr *>(&address), sizeof(address)) ==
      -1) {
    ::close(fd);
    throw std::runtime_error("No se pudo reservar puerto para el test");
  }

  socklen_t address_size = sizeof(address);
  if (::getsockname(fd, reinterpret_cast<sockaddr *>(&address),
                    &address_size) == -1) {
    ::close(fd);
    throw std::runtime_error("No se pudo obtener puerto para el test");
  }

  uint16_t port = ntohs(address.sin_port);
  ::close(fd);
  return port;
}

template <typename ClientAction, typename ServerAction>
void exchange_lobby_messages(ClientAction client_action,
                             ServerAction server_action) {
  const std::string service = std::to_string(find_available_port());
  Socket listener(service.c_str());
  ClientProtocol client("127.0.0.1", service.c_str());

  std::exception_ptr server_error;
  std::thread server_thread([&] {
    try {
      Socket accepted = listener.accept();
      ServerProtocol protocol(std::move(accepted));
      server_action(protocol);
    } catch (...) {
      server_error = std::current_exception();
    }
  });

  std::exception_ptr client_error;
  try {
    client_action(client);
  } catch (...) {
    client_error = std::current_exception();
    client.shutdown();
  }

  server_thread.join();
  if (server_error)
    std::rethrow_exception(server_error);
  if (client_error)
    std::rethrow_exception(client_error);
}

PlayerOutfitDto test_outfit() {
  return {BOWTIE_HAT, EMO_HAIR, GREE_SHIRT, FARMER_SHORT_PANTS};
}

} // namespace

TEST(LobbyProtocolTest, ClientRequestsAreDecodedByServer) {
  const PlayerOutfitDto outfit = test_outfit();
  std::vector<LobbyRequestDto> requests;

  exchange_lobby_messages(
      [](ClientProtocol &client) {
        client.send_create_match("Aventura", "maps/farm.map");
        client.send_list_matches();
        client.send_list_maps();
        client.send_join_match("ABC123", "Luna", test_outfit());
        client.send_list_saved_matches("Luna");
        client.send_resume_match("SAVE42");
      },
      [&requests](ServerProtocol &server) {
        for (int i = 0; i < 6; ++i)
          requests.push_back(server.receive_lobby_request());
      });

  ASSERT_EQ(requests.size(), 6);

  EXPECT_EQ(requests[0].action, LobbyActionDto::Create);
  EXPECT_EQ(requests[0].match_name, "Aventura");
  EXPECT_EQ(requests[0].map_path, "maps/farm.map");

  EXPECT_EQ(requests[1].action, LobbyActionDto::List);
  EXPECT_EQ(requests[2].action, LobbyActionDto::ListMaps);

  EXPECT_EQ(requests[3].action, LobbyActionDto::Join);
  EXPECT_EQ(requests[3].code, "ABC123");
  EXPECT_EQ(requests[3].player_name, "Luna");
  EXPECT_EQ(requests[3].player_outfit.hat, outfit.hat);
  EXPECT_EQ(requests[3].player_outfit.hair, outfit.hair);
  EXPECT_EQ(requests[3].player_outfit.tshirt, outfit.tshirt);
  EXPECT_EQ(requests[3].player_outfit.pants, outfit.pants);

  EXPECT_EQ(requests[4].action, LobbyActionDto::ListSaved);
  EXPECT_EQ(requests[4].player_name, "Luna");

  EXPECT_EQ(requests[5].action, LobbyActionDto::Resume);
  EXPECT_EQ(requests[5].code, "SAVE42");
}

TEST(LobbyProtocolTest, ServerResponsesAreDecodedByClient) {
  const PlayerOutfitDto outfit = test_outfit();
  std::string created_code;
  std::vector<MatchInfoDto> matches;
  std::vector<MapInfoDto> maps;
  bool join_success = false;
  bool join_failure = true;
  std::vector<SavedMatchInfoDto> saved_matches;
  bool resume_success = false;
  bool resume_failure = true;

  exchange_lobby_messages(
      [&created_code, &matches, &maps, &join_success, &join_failure,
       &saved_matches, &resume_success,
       &resume_failure](ClientProtocol &client) {
        created_code = client.receive_created_match();
        matches = client.receive_match_list();
        maps = client.receive_map_list();
        join_success = client.receive_join_result();
        join_failure = client.receive_join_result();
        saved_matches = client.receive_saved_match_list();
        resume_success = client.receive_resume_result();
        resume_failure = client.receive_resume_result();
      },
      [&outfit](ServerProtocol &server) {
        server.send_match_created("MATCH42");
        server.send_match_list({{"ROOM1", "La granja", 2},
                                {"ROOM2", "La caverna", 1}});
        server.send_map_list({{"Granja", "maps/farm.map"},
                              {"Caverna", "maps/cave.map"}});
        server.send_join_result(true);
        server.send_join_result(false);

        SavedMatchInfoDto saved_match;
        saved_match.code = "SAVE42";
        saved_match.name = "Partida guardada";
        saved_match.day = 300;
        saved_match.multiplayer = true;
        saved_match.characters = {{"Luna", outfit}, {"Sol", outfit}};
        server.send_saved_match_list({saved_match});

        server.send_resume_result(true);
        server.send_resume_result(false);
      });

  EXPECT_EQ(created_code, "MATCH42");

  ASSERT_EQ(matches.size(), 2);
  EXPECT_EQ(matches[0].code, "ROOM1");
  EXPECT_EQ(matches[0].name, "La granja");
  EXPECT_EQ(matches[0].players, 2);
  EXPECT_EQ(matches[1].code, "ROOM2");
  EXPECT_EQ(matches[1].name, "La caverna");
  EXPECT_EQ(matches[1].players, 1);

  ASSERT_EQ(maps.size(), 2);
  EXPECT_EQ(maps[0].name, "Granja");
  EXPECT_EQ(maps[0].path, "maps/farm.map");
  EXPECT_EQ(maps[1].name, "Caverna");
  EXPECT_EQ(maps[1].path, "maps/cave.map");

  EXPECT_TRUE(join_success);
  EXPECT_FALSE(join_failure);

  ASSERT_EQ(saved_matches.size(), 1);
  EXPECT_EQ(saved_matches[0].code, "SAVE42");
  EXPECT_EQ(saved_matches[0].name, "Partida guardada");
  EXPECT_EQ(saved_matches[0].day, 300);
  EXPECT_TRUE(saved_matches[0].multiplayer);
  ASSERT_EQ(saved_matches[0].characters.size(), 2);
  EXPECT_EQ(saved_matches[0].characters[0].name, "Luna");
  EXPECT_EQ(saved_matches[0].characters[1].name, "Sol");
  EXPECT_EQ(saved_matches[0].characters[0].outfit.hat, outfit.hat);
  EXPECT_EQ(saved_matches[0].characters[0].outfit.hair, outfit.hair);
  EXPECT_EQ(saved_matches[0].characters[0].outfit.tshirt, outfit.tshirt);
  EXPECT_EQ(saved_matches[0].characters[0].outfit.pants, outfit.pants);

  EXPECT_TRUE(resume_success);
  EXPECT_FALSE(resume_failure);
}
