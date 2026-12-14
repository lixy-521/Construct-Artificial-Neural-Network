//---------------------------------------------------------------------
//【文件名】 TxtExporter.hpp
//【功能模块和目的】 写入文件
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------

#ifndef TXT_EXPORTER_HPP
#define TXT_EXPORTER_HPP

#include "Network.hpp"

#include <string>
#include <fstream>

//---------------------------------------------------------------------
//【类名】 TxtExporter
//【功能】 神经网络文本导出器，将网络结构导出为文本格式文件
//【接口说明】
//    核心功能：
//      - ExportToFile(): 将整个网络导出到指定文本文件
//    私有辅助方法：
//      - WriteNetworkInfo(): 写入网络基本信息（名称、层数等）
//      - WriteLayers(): 递归写入各层详细信息
//【开发者及日期】 李翔宇 2025.7.25
//【更改记录】
//---------------------------------------------------------------------
class TxtExporter {
public:
    // 禁止拷贝构造
    TxtExporter() = default;
    // 禁止拷贝赋值
    TxtExporter(const TxtExporter&) = delete;
    // 禁止移动构造
    TxtExporter& operator=(const TxtExporter&) = delete;
    // 导出网络到指定文件
    void ExportToFile(const std::string& fileName, const Network& network);
    
private:
    // 写入网络基本信息
    void WriteNetworkInfo(std::ofstream& out, const Network& network);
    // 写入层信息
    void WriteLayers(std::ofstream& out, const Network& network);
};

#endif // TXT_EXPORTER_HPP