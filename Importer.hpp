#ifndef IMPORTER_HPP
#define IMPORTER_HPP

#include "Network.hpp"

#include <string>
#include <memory>
#include <vector>

//-----------------------------------------------------------------------------
// 【枚举名】ImportResult
// 【功能】定义神经网络导入操作的结果状态码
// 【枚举值说明】
//      1. OK：导入成功
//      2. FILE_ERROR：文件操作错误（如文件不存在或无法读取）
//      3. FORMAT_ERROR：数据格式不符合预期
//      4. INVALID_NETWORK_INDEX：提供的网络索引无效
// 【使用场景】
//      1. 作为ImportFromFile/ImportFromString等导入方法的返回值
//      2. 用于错误处理和日志记录
// 【开发者及日期】李翔宇 2025.7.25
// 【更改记录】2025.7.26 添加INVALID_NETWORK_INDEX枚举值
//-----------------------------------------------------------------------------
enum class ImportResult {
    OK,
    FILE_ERROR,
    FORMAT_ERROR,
    INVALID_NETWORK_INDEX
};

//-----------------------------------------------------------------------------
// 【类名】Importer
// 【功能】神经网络导入器基类，定义网络导入的统一接口
// 【接口说明】
//      1. 核心接口：
//          - ImportFromFile()：从文件导入网络结构（提供默认实现）
//          - ImportFromString()：从字符串导入网络结构（纯虚函数，需子类实现）
//          - ImportToNetwork()：直接导入到指定网络对象
//      2. 设计模式：策略模式（作为基类，允许派生不同导入实现）
// 【开发者及日期】李翔宇 2025.7.25
// 【更改记录】2025.7.26 添加ImportToNetwork接口
//-----------------------------------------------------------------------------
class Importer {
public:
    virtual ~Importer() = default;
    
    // 从文件导入网络结构
    virtual ImportResult ImportFromFile(const std::string& filename, Network& network) const = 0;
    // 从字符串导入网络结构
    virtual ImportResult ImportFromString(const std::string& config, Network& network) const = 0;
    
    // 原始接口保持兼容
    virtual std::unique_ptr<Network> ImportFromFile(const std::string& filename) const = 0;
    virtual std::unique_ptr<Network> ImportFromString(const std::string& config) const = 0;


protected:
    // 读取文件内容到字符串
    std::string ReadFileToString(const std::string& filename) const;
};

#endif // IMPORTER_HPP