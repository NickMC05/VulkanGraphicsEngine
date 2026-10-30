#pragma once

#include "device.h"
#include <array>
#include <string>

class Texture
{
    public:

        Texture(
            Device &device,
            const std::string &filepath,
            VkFormat format = VK_FORMAT_R8G8B8A8_SRGB,
            std::array<unsigned char, 4> fallback = {255, 255, 255, 255});

        ~Texture();
        Texture(const Texture &) = delete;
        Texture &operator=(const Texture &) = delete;

        VkDescriptorImageInfo descriptorInfo() const;

    private:

        Device &device;
        VkImage image = VK_NULL_HANDLE;
        VkDeviceMemory imageMemory = VK_NULL_HANDLE;
        VkImageView imageView = VK_NULL_HANDLE;
        VkSampler sampler = VK_NULL_HANDLE;
};
