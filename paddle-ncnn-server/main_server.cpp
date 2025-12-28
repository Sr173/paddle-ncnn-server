#include "logging.h"
#include "http_server.h"

#if NCNN_VULKAN
#include "gpu.h"
#endif

#include <csignal>
#include <memory>

std::unique_ptr<OCRHttpServer> g_server;

void signal_handler(int signal)
{
    PLOGI << "Received signal " << signal << ", shutting down...";
    if (g_server)
    {
        g_server->Stop();
    }
    exit(0);
}

int main(int argc, char *argv[])
{
    // Initialize logger
    static plog::ConsoleAppender<plog::MyFormatter> console_appender;
    plog::init(plog::info, &console_appender);

#if NCNN_VULKAN
    // Check GPU support
    int gpu_count = ncnn::get_gpu_count();
    PLOGI << "=== ncnn GPU Info ===";
    PLOGI << "GPU count: " << gpu_count;

    if (gpu_count > 0)
    {
        int default_gpu = ncnn::get_default_gpu_index();
        PLOGI << "Default GPU index: " << default_gpu;

        const ncnn::GpuInfo& gpu_info = ncnn::get_gpu_info(default_gpu);
        PLOGI << "GPU device name: " << gpu_info.device_name();
        PLOGI << "Support FP16: " << (gpu_info.support_fp16_storage() ? "Yes" : "No");
        PLOGI << "Support INT8: " << (gpu_info.support_int8_storage() ? "Yes" : "No");
    }
    else
    {
        PLOGW << "No GPU detected, using CPU for inference";
    }
    PLOGI << "==============================";
#endif

    // Get args
    int port = 8080;
    std::string config_path;

    if (argc >= 2)
    {
        // First arg could be config file or port number
        std::string first_arg = argv[1];
        if (first_arg.find(".json") != std::string::npos)
        {
            // It's a config file
            config_path = first_arg;
            if (argc >= 3)
            {
                port = std::atoi(argv[2]);
            }
        }
        else
        {
            // It's a port number
            port = std::atoi(argv[1]);
        }
    }

    PLOGI << "Starting OCR HTTP Server...";
    PLOGI << "Port: " << port;
    if (config_path.empty())
    {
        PLOGI << "Config: Using default v5 models";
    }
    else
    {
        PLOGI << "Config: " << config_path;
    }

    // Setup signal handlers
    std::signal(SIGINT, signal_handler);
    std::signal(SIGTERM, signal_handler);

    // Create and initialize server
    if (config_path.empty())
    {
        g_server = std::make_unique<OCRHttpServer>(port);
    }
    else
    {
        g_server = std::make_unique<OCRHttpServer>(config_path, port);
    }
    
    if (!g_server->Initialize())
    {
        PLOGE << "Failed to initialize OCR HTTP server";
        return -1;
    }

    // Start server (blocking)
    g_server->Start();

    return 0;
}
