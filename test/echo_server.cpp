#include "EventLoop.h"
#include "TcpServer.h"
#include <thread>

using namespace cloud::net;

int main() {
    EventLoop event_loop(std::thread::hardware_concurrency());
    event_loop.Start();
    TcpServer server(&event_loop);
    if (server.Start("127.0.0.1", 2002) == false) {
        return -1;
    }
    getchar();
    return 0;
}