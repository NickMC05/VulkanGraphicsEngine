#pragma once
#include <string>
#include <vector>

class Pipeline {

    public:

        // Constructor that takes vertex and fragment shader file paths
        Pipeline(const std::string& vertFilepath, const std::string& fragFilepath);

    private:

        // Read a file and return its contents as a vector of characters
        static std::vector<char> readFile(const std::string& filepath);

        // Create a graphics pipeline using the provided vertex and fragment shader file paths
        void createGraphicsPipeline(const std::string& vertFilepath, const std::string& fragFilepath);

};
