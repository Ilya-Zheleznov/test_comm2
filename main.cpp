#include <httplib.h>         // cpp-httplib (заголовочный файл)
#include <cstdio>
#include <memory>
#include <string>
#include <thread>
#include <chrono>
#include <sstream>
#include <array>

// Функция выполнения команды и возврата вывода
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

int main() {
    httplib::Server srv;

    // SSE endpoint
    srv.Get("/stream", [](const httplib::Request&, httplib::Response& res) {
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
                    // Каждую строку вывода отправляем как отдельное поле data:
                    while (std::getline(iss, line)) {
                        sse_msg << "data: " << line << "\n";
                    }
                    // Завершаем сообщение пустой строкой
                    sse_msg << "\n";
                    sink.write(sse_msg.str().c_str(), sse_msg.str().size());
                    std::this_thread::sleep_for(std::chrono::seconds(2));
                }
                return true; // завершили
            }
        );
    });

    std::cout << "Сервер запущен на http://localhost:8080\n";
    srv.listen("0.0.0.0", 8080);
}