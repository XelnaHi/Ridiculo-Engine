//
// Created by Teo on 2026-12-10.
//

#include "FileUtility.h"

#include <filesystem>
#include <iostream>

int FileUtility::AmountOfFilesInDirectory(const std::string &directory) {
    int amount = 0;

    // Get all subfolders one layer down from parent folder
    if (!std::filesystem::exists(directory) || !std::filesystem::is_directory(directory)) {
        std::cout << "Tried to query a parent folder that does not exist: " << directory << std::endl;
        return amount;
    }

    for (const auto &file: std::filesystem::directory_iterator(directory)) {
        if (file.is_regular_file()) {
            amount++;
        }
    }

    return amount;
}

std::vector<std::string> FileUtility::GetAllFilesInDirectory(const std::string &directory) {
    std::vector<std::string> files;

    // Get all subfolders one layer down from parent folder
    if (!std::filesystem::exists(directory) || !std::filesystem::is_directory(directory)) {
        std::cout << "Tried to query a parent folder that does not exist: " << directory << std::endl;
        return files;
    }

    for (const auto &file: std::filesystem::directory_iterator(directory)) {
        if (file.is_regular_file()) {
            files.push_back(file.path().string());
        }
    }

    return files;
}
