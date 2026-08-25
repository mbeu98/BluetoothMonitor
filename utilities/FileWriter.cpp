#include "FileWriter.hpp"
#include <chrono>

FileWriter::FileWriter(std::string fileName){
  std::filesystem::path filePath = fileName + ".txt";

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
