//
// Created by Teo on 2026-12-10.
//

#ifndef RIDICULOENGINE_FILEUTILITY_H
#define RIDICULOENGINE_FILEUTILITY_H
#include <string>
#include <vector>


class FileUtility {
public:
    static int AmountOfFilesInDirectory(const std::string &directory);
    static std::vector<std::string> GetAllFilesInDirectory(const std::string &directory);
};


#endif //RIDICULOENGINE_FILEUTILITY_H
