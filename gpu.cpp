#include "ft_vox.hpp"

std::string vendorIdToString(uint32_t vendorId) {
    switch (vendorId) {
        case 0x10DE: return "NVIDIA";
        case 0x1002: return "AMD";
        case 0x8086: return "Intel";
        case 0x13B5: return "ARM";
        case 0x5143: return "Qualcomm";
        case 0x1010: return "Imagination Technologies";
        case 0x10000: return "Khronos";
        case 0x10005: return "Mesa";
        default:     return "Unknown Vendor (0x" + std::to_string(vendorId) + ")";
    }
}

std::string getPhysicalDeviceInfo(VkPhysicalDevice device) {
    VkPhysicalDeviceProperties props;
    vkGetPhysicalDeviceProperties(device, &props);

    std::stringstream ss;

    ss <<  "GPU: " << std::string(props.deviceName) << "\n"
        << "  vendor: " << vendorIdToString(props.vendorID) << "\n"
        << "  deviceID: 0x" << std::hex << props.deviceID << std::dec << "\n"
        << "  deviceType: 0x" << std::hex << props.deviceType << std::dec << "\n"
        << "  apiVersion: 0x" << props.apiVersion << std::dec << "\n";
    return ss.str();
}
