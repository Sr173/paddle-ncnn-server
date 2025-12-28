#include "http_server.h"
#include "logging.h"
#include "json/json.hpp"
#include <opencv2/opencv.hpp>
#include <vector>

using json = nlohmann::json;

OCRHttpServer::OCRHttpServer(const std::string& config_path, int port)
    : config_path_(config_path)
    , port_(port)
    , initialized_(false)
{
    server_ = std::make_unique<httplib::Server>();
    ocr_engine_ = std::make_unique<OCR::OCREngine>();
}

OCRHttpServer::OCRHttpServer(int port)
    : config_path_("")
    , port_(port)
    , initialized_(false)
{
    server_ = std::make_unique<httplib::Server>();
    ocr_engine_ = std::make_unique<OCR::OCREngine>();
}

OCRHttpServer::~OCRHttpServer()
{
    Stop();
}

bool OCRHttpServer::Initialize()
{
    if (initialized_)
        return true;

    // Initialize OCR engine
    bool init_success = false;
    if (config_path_.empty())
    {
        // Use default v5 models
        PLOGI << "Using default v5 models configuration";
        init_success = ocr_engine_->Initialize();
    }
    else
    {
        // Use config file
        init_success = ocr_engine_->Initialize(config_path_.c_str());
    }

    if (!init_success)
    {
        PLOGE << "Failed to initialize OCR engine";
        return false;
    }

    SetupRoutes();
    initialized_ = true;
    PLOGI << "OCR HTTP Server initialized successfully";
    return true;
}

void OCRHttpServer::SetupRoutes()
{
    // Health check endpoint
    server_->Get("/health", [](const httplib::Request&, httplib::Response& res) {
        json response = {
            {"status", "ok"},
            {"service", "paddle-ocr-server"}
        };
        res.set_content(response.dump(), "application/json");
    });

    // OCR endpoint - POST binary image data
    server_->Post("/ocr", [this](const httplib::Request& req, httplib::Response& res) {
        HandleOCRRequest(req, res);
    });

    PLOGI << "HTTP routes configured";
}

void OCRHttpServer::HandleOCRRequest(const httplib::Request& req, httplib::Response& res)
{
    try
    {
        // Check if body contains image data
        if (req.body.empty())
        {
            json error_response = {
                {"success", false},
                {"error", "Empty request body"}
            };
            res.status = 400;
            res.set_content(error_response.dump(), "application/json");
            return;
        }

        // Decode image from binary data
        std::vector<uchar> image_data(req.body.begin(), req.body.end());
        cv::Mat image = cv::imdecode(image_data, cv::IMREAD_COLOR_BGR);

        if (image.empty())
        {
            json error_response = {
                {"success", false},
                {"error", "Invalid image data"}
            };
            res.status = 400;
            res.set_content(error_response.dump(), "application/json");
            return;
        }

        // Thread-safe OCR processing
        std::vector<OCR::OCRResult> ocr_results;
        {
            std::lock_guard<std::mutex> lock(ocr_mutex_);
            ocr_results = ocr_engine_->Run(image);
        }

        // Build JSON response
        json response;
        response["success"] = true;
        response["results"] = json::array();

        for (const auto& result : ocr_results)
        {
            json text_item;
            text_item["text"] = result.line.text;
            text_item["score"] = result.box.score;

            // Add bounding box coordinates
            json bbox = json::array();
            for (const auto& pt : result.box.points)
            {
                bbox.push_back({pt.x, pt.y});
            }
            text_item["bbox"] = bbox;

            response["results"].push_back(text_item);
        }

        res.set_content(response.dump(), "application/json");
    }
    catch (const std::exception& e)
    {
        PLOGE << "Error processing OCR request: " << e.what();
        json error_response = {
            {"success", false},
            {"error", e.what()}
        };
        res.status = 500;
        res.set_content(error_response.dump(), "application/json");
    }
}

void OCRHttpServer::Start()
{
    if (!initialized_)
    {
        PLOGE << "Server not initialized. Call Initialize() first.";
        return;
    }

    PLOGI << "Starting HTTP server on port " << port_;
    PLOGI << "Endpoints:";
    PLOGI << "  GET  /health - Health check";
    PLOGI << "  POST /ocr    - OCR recognition (binary image data)";
    
    // This is blocking call
    if (!server_->listen("0.0.0.0", port_))
    {
        PLOGE << "Failed to start server on port " << port_;
    }
}

void OCRHttpServer::Stop()
{
    if (server_)
    {
        server_->stop();
        PLOGI << "HTTP server stopped";
    }
}
