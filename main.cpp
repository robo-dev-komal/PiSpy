// Komal's Raspberry Pi 5 CCTV Stream
// Captures from Logitech USB webcam and serves live video over HTTP
#include "httplib.h"
#include <opencv2/opencv.hpp>
#include <sstream>
#include <thread>
#include <chrono>
#include <iostream>

int main() {
    // 0 = /dev/video0. If you have multiple cameras, try 1, 2, etc.
    cv::VideoCapture cap(0);

    if (!cap.isOpened()) {
        std::cerr << "ERROR: Cannot open webcam. Check with 'v4l2-ctl --list-devices'\n";
        return -1;
    }

    // Keep resolution modest for smooth streaming on Pi 5 over Wi-Fi
    cap.set(cv::CAP_PROP_FRAME_WIDTH, 640);
    cap.set(cv::CAP_PROP_FRAME_HEIGHT, 480);

    httplib::Server svr;

    // Simple HTML page with the video embedded
    svr.Get("/", [](const httplib::Request&, httplib::Response& res) {
        std::string html =
            "<html><head><title>Komal's CCTV</title></head>"
            "<body style='background:#111;text-align:center;'>"
            "<h2 style='color:#eee;font-family:sans-serif;'>Live Feed</h2>"
            "<img src='/stream' style='max-width:95%;border:3px solid #444;'/>"
            "</body></html>";
        res.set_content(html, "text/html");
    });

    // The actual MJPEG stream endpoint
    svr.Get("/stream", [&](const httplib::Request&, httplib::Response& res) {
        res.set_chunked_content_provider(
            "multipart/x-mixed-replace; boundary=frame",
            [&](size_t, httplib::DataSink& sink) {
                cv::Mat frame;
                while (cap.read(frame)) {
                    std::vector<uchar> buf;
                    cv::imencode(".jpg", frame, buf, {cv::IMWRITE_JPEG_QUALITY, 70});

                    std::ostringstream header;
                    header << "--frame\r\n"
                           << "Content-Type: image/jpeg\r\n"
                           << "Content-Length: " << buf.size() << "\r\n\r\n";

                    std::string h = header.str();
                    if (!sink.write(h.c_str(), h.size())) break;
                    if (!sink.write(reinterpret_cast<char*>(buf.data()), buf.size())) break;
                    if (!sink.write("\r\n", 2)) break;

                    std::this_thread::sleep_for(std::chrono::milliseconds(50)); // ~20 fps
                }
                return true;
            }
        );
    });

    std::cout << "CCTV server running.\n";
    std::cout << "Open http://<your-pi-ip>:8080 in a browser on the same network.\n";

    svr.listen("0.0.0.0", 8080);
    return 0;
}