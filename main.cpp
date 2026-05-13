#include <array>
#include <chrono>
#include <cstdio>
#include <memory>
#include <string>
#include <thread>
#include <csignal>
#include <cstdlib>
#include <sstream>

#include <httplib.h>

std::unique_ptr<httplib::Server> srv{};

std::string exec_command(const std::string& cmd) {
    std::array<char, 256> buffer;
    std::string result;
    std::unique_ptr<FILE, decltype(&pclose)> pipe(popen(cmd.c_str(), "r"), pclose);
    if (!pipe) return "";
    while (fgets(buffer.data(), buffer.size(), pipe.get()) != nullptr) {
        result += buffer.data();
    }
    return result;
}

void signal_handler(int) {
    if (srv) {
        srv->stop();
    }
}

int main() {
    std::signal(SIGINT, signal_handler);
    std::signal(SIGTERM, signal_handler);
    
    srv = std::make_unique<httplib::Server>();

    srv->Get("/stream", [](const httplib::Request&, httplib::Response& res) {
        res.set_header("Access-Control-Allow-Origin", "*");
        res.set_header("Content-Type", "text/event-stream");
        res.set_header("Cache-Control", "no-cache");
        res.set_header("Connection", "keep-alive");
        res.set_chunked_content_provider(
            "text/event-stream",
            [](size_t /*offset*/, httplib::DataSink &sink) {
                while (sink.is_writable()) {
                    std::string output = exec_command("top -b -n 1");
                    std::istringstream iss(output);
                    std::string line;
                    std::stringstream sse_msg;
                    while (std::getline(iss, line)) {
                        sse_msg << "data: " << line << "\n";
                    }
                    sse_msg << "\n";
                    sink.write(sse_msg.str().c_str(), sse_msg.str().size());
                    std::this_thread::sleep_for(std::chrono::seconds(2));
                }
                return true;
            }
        );
    });

    std::cout << "Сервер запущен на http://localhost:8080\n";
    srv->listen("0.0.0.0", 8080);

    return  EXIT_SUCCESS;
}