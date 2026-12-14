//---------------------------------------------------------------------
//【文件名】 TxtExporter.cpp
//【功能模块和目的】 写入文件
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------

#include "TxtExporter.hpp"
#include "Layer.hpp"

#include <iomanip>


//---------------------------------------------------------------------
//【函数名称】 exportToFile
//【函数功能】 将神经网络导出到文本文件
//【参数】 
//     - fileName (输入参数): 目标文件名
//     - network (输入参数): 要导出的神经网络引用
//【返回值】 无
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
void TxtExporter::ExportToFile(const std::string& fileName, const Network& network) {
    std::ofstream outFile(fileName);
    if (!outFile.is_open()) {
        throw std::runtime_error("无法打开文件进行写入: " + fileName);
    }
    
    // 写入网络信息
    WriteNetworkInfo(outFile, network);
    
    // 写入层信息
    WriteLayers(outFile, network);

    outFile.close();
}

//---------------------------------------------------------------------
//【函数名称】 WriteNetworkInfo
//【函数功能】 写入网络基本信息到输出流
//【参数】 
//     - out (输入输出参数): 输出文件流
//     - network (输入参数): 神经网络引用
//【返回值】 无
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
void TxtExporter::WriteNetworkInfo(std::ofstream& out, const Network& network) {
    out << "=== 神经网络信息 ===" << "\n";
    out << "网络ID: " << network.GetID() << "\n";
    out << "层数: " << network.GetLayerSize() << "\n";
    out << "\n";
}

//---------------------------------------------------------------------
//【函数名称】 WriteLayers
//【函数功能】 写入网络各层详细信息到输出流
//【参数】 
//     - out (输入输出参数): 输出文件流
//     - network (输入参数): 神经网络引用
//【返回值】 无
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
void TxtExporter::WriteLayers(std::ofstream& out, const Network& network) {
    out << "=== 层详细信息 ===" << "\n";
    
    for (size_t i = 0; i < network.GetLayerSize(); ++i) {
        const Layer& layer = network[i];
        out << "层 " << i << ":\n";
        out << "  神经元数量: " << layer.GetNeuronSize() << "\n";
        
        // 写入神经元权重（如果有）
        out << "  权重:\n";
        for (size_t j =  0; j < layer.GetNeuronSize(); ++j) {
            out << "    神经元 " << j << ": ";
            const auto& weights = layer[j].GetWeights();
            for (const auto& weight : weights) {
                out << std::fixed << std::setprecision(4) << weight << " ";
            }
            out << "\n";
        }
        out << "\n";
    }
}