#pragma once

#include "ocr_engine.h"
#include "httplib.h"
#include <memory>
#include <mutex>

class OCRHttpServer {
public:
    OCRHttpServer(const std::string& config_path, int port = 8080);
    explicit OCRHttpServer(int port = 8080);  // Use default v5 models
    ~OCRHttpServer();

    bool Initialize();
    void Start();
    void Stop();

private:
    void SetupRoutes();
    void HandleOCRRequest(const httplib::Request& req, httplib::Response& res);

    std::unique_ptr<httplib::Server> server_;
    std::unique_ptr<OCR::OCREngine> ocr_engine_;
    std::mutex ocr_mutex_;  // Protect OCR engine from concurrent access
    std::string config_path_;
    int port_;
    bool initialized_;
};
