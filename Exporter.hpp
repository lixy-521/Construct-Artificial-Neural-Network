//---------------------------------------------------------------------
//【文件名】 Exporter.hpp
//【功能模块和目的】 导出神经网络结构和参数到文件或字符串
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------

#ifndef EXPORTER_H
#define EXPORTER_H

#include "Network.hpp"

#include <string>
#include <fstream>

//------------------------------------------------------------------------------
// 【类名】Exporter
// 【功能】神经网络导出器，负责将神经网络结构导出到文件或字符串
// 【设计模式】工具类（静态方法类）
// 【主要功能】
//     1. 将整个网络导出到指定文件
//     2. 将整个网络导出为字符串
// 【私有方法】
//     1. 导出单个层信息到输出流
//     2. 导出单个神经元信息到输出流
// 【开发者及日期】 李翔宇2025.7.25
// 【更改记录】
//------------------------------------------------------------------------------
class Exporter {
public:
    // 导出网络到文件
    static void ExportToFile(const Network& network, const std::string& filename);
    // 导出网络为字符串
    static std::string ExportToString(const Network& network);

    // 禁止拷贝构造
    Exporter() = default;
    // 禁止拷贝构造
    Exporter(const Exporter&) = delete;
    // 禁止拷贝赋值
    Exporter& operator=(const Exporter&) = delete;
    
private:
    // 导出层信息
    static void ExportLayer(std::ostream& os, const Layer& layer);
    // 导出神经元信息
    static void ExportNeuron(std::ostream& os, const Neuron& neuron);
};

#endif // EXPORTER_H