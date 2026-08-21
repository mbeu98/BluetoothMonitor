#include "FileWriter.hpp"
#include <chrono>

FileWriter::FileWriter(std::string fileName){
  std::filesystem::path filePath = fileName + ".txt";

  if(std::filesystem::exists(filePath)){
    filePath = getRandomFilename(fileName);
  }

  std::ofstream outputFile;
  outputFile.open(filePath.string());
  if(outputFile.is_open()){
    std::cout << "File created: " << filePath.string() << '\n';
    file = filePath.string();
    outputFile.close();
  }
  else {
    std::cout << "File could not be created." << '\n';
  }
}


std::filesystem::path FileWriter::getRandomFilename(std::string& fileName){
  std::string randomFileName{};
  auto now = std::chrono::system_clock::now();
  auto milliseconds = std::chrono::duration_cast<std::chrono::milliseconds>(now.time_since_epoch()).count();
  std::string millisecondsString = std::to_string(milliseconds);
  randomFileName = fileName + millisecondsString + ".txt";
  return randomFileName;
}

void FileWriter::write(const std::string &text) const {
  std::ofstream outputFile;
  outputFile.open(file, std::ios::app);
  if(outputFile.is_open()){
    outputFile << text << '\n';
    outputFile.close();
  }
  else {
    std::cout << "File could not be written." << '\n';
  }

}
