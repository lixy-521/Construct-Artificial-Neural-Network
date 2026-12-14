#include "Importer.hpp"

#include <fstream>
#include <sstream>
#include <stdexcept>

//---------------------------------------------------------------------
//【函数名称】 ImportFromFile
//【函数功能】 从指定文件导入神经网络到现有网络对象
//【参数】
//     - filename: 输入参数，要导入的文件路径
//     - network: 输出参数，导入的目标网络对象
//【返回值】 ImportResult 导入结果状态枚举
//【异常处理】 捕获文件读取异常并返回FILE_ERROR状态
//【开发者及日期】 李翔宇 2025.7.25
//【更改记录】 
//---------------------------------------------------------------------
ImportResult Importer::ImportFromFile(const std::string& filename, Network& network) const {
    try {
        return ImportFromString(ReadFileToString(filename), network);
    } catch (const std::exception&) {
        return ImportResult::FILE_ERROR;
    }
}

//---------------------------------------------------------------------
//【函数名称】 ImportFromFile（重载版本）
//【函数功能】 从指定文件导入并返回新网络对象
//【参数】
//     - filename: 输入参数，要导入的文件路径
//【返回值】 Network 新创建的神经网络对象
//【异常】 当导入失败时抛出std::runtime_error
//【开发者及日期】 李翔宇 2025.7.25
//【更改记录】 
//---------------------------------------------------------------------
std::unique_ptr<Network> Importer::ImportFromFile(const std::string& filename) const {
    auto network = std::make_unique<Network>();
    auto result = ImportFromFile(filename, *network);
    if (result != ImportResult::OK) {
        throw std::runtime_error("Failed to import network from file");
    }
    return network;
}
//---------------------------------------------------------------------
//【函数名称】 ReadFileToString
//【函数功能】 将文件内容读取到字符串
//【参数】
//     - filename: 输入参数，要读取的文件路径
//【返回值】 std::string 包含文件内容的字符串
//【异常】 当文件打开失败时抛出std::runtime_error
//【开发者及日期】 李翔宇 2025.7.25
//【更改记录】 
//---------------------------------------------------------------------
std::string Importer::ReadFileToString(const std::string& filename) const {
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Cannot open file: " + filename);
    }

    std::stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}