#pragma once
#include <iostream>
#include <fstream>
#include <filesystem>

class FileWriter {
  public:
    FileWriter(std::string fileName);
    FileWriter() = delete;
    ~FileWriter() = default;
    FileWriter(const FileWriter&) = delete;
    FileWriter& operator=(const FileWriter&) = delete;
    FileWriter(FileWriter&&) = delete;
    FileWriter& operator=(FileWriter&&) = delete;

    void write(const std::string &text) const;

  private:
  std::filesystem::path getRandomFilename(std::string& fileName);

  std::string file;

};


