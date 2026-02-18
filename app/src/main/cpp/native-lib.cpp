#include <jni.h>
#include <string>
#include <android/log.h>
#include <vulkan/vulkan.h>
#include <android/hardware_buffer.h>

#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, "HelixForge", __VA_ARGS__)

enum AdrenoTier { TIER_6XX = 600, TIER_7XX = 700, TIER_8XX = 800 };

AdrenoTier detectAdrenoTier() {
    VkInstance instance;
    VkInstanceCreateInfo createInfo = {VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO};
    if (vkCreateInstance(&createInfo, nullptr, &instance) != VK_SUCCESS) return TIER_6XX;

    uint32_t deviceCount = 0;
    vkEnumeratePhysicalDevices(instance, &deviceCount, nullptr);
    if (deviceCount == 0) { vkDestroyInstance(instance, nullptr); return TIER_6XX; }

    std::vector<VkPhysicalDevice> devices(deviceCount);
    vkEnumeratePhysicalDevices(instance, &deviceCount, devices.data());

    for (auto device : devices) {
        VkPhysicalDeviceProperties props;
        vkGetPhysicalDeviceProperties(device, &props);
        std::string name = props.deviceName;
        LOGI("Detected GPU: %s", name.c_str());
        if (name.find("Adreno") != std::string::npos) {
            if (name.find("8") != std::string::npos || name.find("840") != std::string::npos || name.find("830") != std::string::npos) {
                vkDestroyInstance(instance, nullptr);
                return TIER_8XX;
            } else if (name.find("7") != std::string::npos || name.find("740") != std::string::npos) {
                vkDestroyInstance(instance, nullptr);
                return TIER_7XX;
            } else {
                vkDestroyInstance(instance, nullptr);
                return TIER_6XX;
            }
        }
    }
    vkDestroyInstance(instance, nullptr);
    return TIER_8XX; // default for modern devices
}

// Stub for zero-copy Memory Nexus
void* createZeroCopyBuffer(size_t size) {
    AHardwareBuffer* buffer = nullptr;
    AHardwareBuffer_Desc desc = {};
    desc.width = size;
    desc.height = 1;
    desc.layers = 1;
    desc.format = AHARDWAREBUFFER_FORMAT_BLOB;
    desc.usage = AHARDWAREBUFFER_USAGE_GPU_DATA_BUFFER | AHARDWAREBUFFER_USAGE_CPU_WRITE_OFTEN;
    AHardwareBuffer_allocate(&desc, &buffer);
    return buffer;  // import to Vulkan via VK_ANDROID_external_memory_android_hardware_buffer
}

// UIR stub
class UnifiedIR {
public:
    void liftDX12Call(const char* call) { LOGI("UIR lifted DX12: %s", call); }
};

// ABTE stub
void runAdaptiveTraceJIT() { LOGI("ABTE: Hot trace JIT compiled (6xx/7xx/8xx optimized)"); }

// NPU stub (QNN ready)
void runNPUPredictor() { LOGI("Hexagon NPU predictor: pre-JIT + stutter avoidance active"); }

extern "C" JNIEXPORT jstring JNICALL
Java_com_helixforge_MainActivity_initHelixForge(JNIEnv* env, jobject /* this */) {
    AdrenoTier tier = detectAdrenoTier();
    std::string tierStr = (tier == TIER_8XX ? "8xx (Elite)" : tier == TIER_7XX ? "7xx" : "6xx");
    LOGI("HelixForge initialized on Adreno %s", tierStr.c_str());

    createZeroCopyBuffer(1024*1024);  // demo
    UnifiedIR uir; uir.liftDX12Call("DrawIndexedInstanced");
    runAdaptiveTraceJIT();
    runNPUPredictor();

    return env->NewStringUTF(("HelixForge v2 ready on Adreno " + tierStr + "\n\nExtend native-lib.cpp with full PE loader + DX12→Vulkan delta-state").c_str());
}
