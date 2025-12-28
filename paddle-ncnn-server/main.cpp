#include "logging.h"
#include "ocr_engine.h"

#if NCNN_VULKAN
#include "gpu.h"
#endif

#include <opencv2/opencv.hpp>

int main(int argc, char *argv[])
{
    // initialize logger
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
        PLOGI << "GPU type: " << gpu_info.type();
        PLOGI << "Vulkan API version: " << gpu_info.api_version();
        PLOGI << "Driver version: " << gpu_info.driver_version();
        PLOGI << "Support FP16: " << (gpu_info.support_fp16_storage() ? "Yes" : "No");
        PLOGI << "Support INT8: " << (gpu_info.support_int8_storage() ? "Yes" : "No");
        PLOGI << "==============================";
    }
    else
    {
        PLOGW << "No GPU detected, using CPU for inference";
    }
#else
    PLOGI << "ncnn compiled without Vulkan support, using CPU only";
#endif

    // get args
    if (argc < 3)
    {
        PLOGI << "Usage: " << argv[0] << " config image";
        return 0;
    }

    // create ocr
    OCR::OCREngine ocr;
    if (!ocr.Initialize(argv[1]))
        return -1;

    // load image
    cv::Mat image = cv::imread(argv[2], cv::IMREAD_COLOR_BGR);
    if (image.empty())
        return -1;

    auto ocr_results = ocr.Run(image);

    PLOGI << "[Text]";
    for (const auto &res : ocr_results)
    {
        PLOGI << res.line.text;
    }

    return 0;
}
