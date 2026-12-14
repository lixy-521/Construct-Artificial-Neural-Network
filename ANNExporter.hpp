//---------------------------------------------------------------------
// 【文件名】 ANNExporter.hpp
// 【功能模块和目的】 导出神经网络结构和参数到文件或字符串 --.ANN专用
// 【开发者及日期】 李翔宇 2025.7.24
// 【更改记录】
//---------------------------------------------------------------------

#ifndef ANNEXPORTER_HPP
#define ANNEXPORTER_HPP

#include "Exporter.hpp"
#include "Network.hpp"

#include <vector>
#include <map>

//------------------------------------------------------------------------------
// 【类名】ANNExporter
// 【功能】神经网络导出器，负责将神经网络结构导出到文件或字符串
// 【接口说明】
//    exportToFile: 静态方法，将网络导出到指定文件
//    exportToString: 静态方法，将网络导出为字符串
// 【私有方法说明】
//    exportNetworkMetadata: 导出网络元数据
//    exportNeurons: 导出神经元信息
//    exportLayers: 导出层信息
//    exportConnections: 导出连接信息
//    buildNeuronIdMap: 构建神经元ID映射表
// 【开发者及日期】 李翔宇2025.7.25
// 【更改记录】
//------------------------------------------------------------------------------
class ANNExporter : public Exporter{
public:
    // 导出到文件
    static void ExportToFile(const std::string& filename, const Network& network);
    // 导出为字符串
    static std::string ExportToString(const Network& network);
    
    // 禁止拷贝构造
    ANNExporter() = default;
    // 禁止拷贝构造
    ANNExporter(const ANNExporter&) = delete;
    // 禁止拷贝赋值
    ANNExporter& operator=(const ANNExporter&) = delete;

private:
    // 导出网络元数据
    static void ExportNetworkMetadata(std::ostream& os, const Network& network);
    // 导出神经元信息
    static void ExportNeurons(std::ostream& os, const Network& network);
    // 导出层信息
    static void ExportLayers(std::ostream& os, const Network& network,
                             const std::map<size_t, size_t>& neuronIdMap);
    // 导出连接信息
    static void ExportConnections(std::ostream& os, const Network& network,
                                  const std::map<size_t, size_t>& neuronIdMap);
    // 构建神经元ID映射表
    static void BuildNeuronIdMap(const Network& network,
                                 std::map<size_t, size_t>& neuronIdMap);
};

#endif // ANNEXPORTER_HPP