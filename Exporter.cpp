//---------------------------------------------------------------------
//【文件名】 Exporter.cpp
//【功能模块和目的】 导出神经网络结构和参数到文件或字符串
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------

#include "Exporter.hpp"

#include <sstream>
#include <iomanip>
#include <stdexcept>

//---------------------------------------------------------------------
//【函数名称】 export_to_file
//【函数功能】 将神经网络导出到指定文件
//【参数】
//     - network: 输入参数，要导出的神经网络对象
//     - filename: 输入参数，目标文件名
//【返回值】 无
//【异常】 当文件打开失败时抛出std::runtime_error
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】
//---------------------------------------------------------------------
void Exporter::ExportToFile(const Network& network, const std::string& filename) {
    std::ofstream file(filename);
    if (!file) {
        throw std::runtime_error("Failed to open file: " + filename);
    }
    file << ExportToString(network);
    // 文件流析构时会自动关闭
}

//---------------------------------------------------------------------
//【函数名称】 export_to_string
//【函数功能】 将神经网络导出为字符串格式
//【参数】
//     - network: 输入参数，要导出的神经网络对象
//【返回值】 std::string 包含网络结构和参数的字符串
//【特殊说明】 浮点数精度固定为6位小数
//【开发者及日期】 李翔宇 2025.7.25
//【更改记录】
//---------------------------------------------------------------------
std::string Exporter::ExportToString(const Network& network) {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(4); // 设置浮点数精度
    
    // 导出网络元数据
    oss << "# Network: " << network.GetID() << "\n";
    
    // 导出各层信息
    for (const auto& layer : network.GetLayers()) {
        ExportLayer(oss, *layer);
    }
    
    return oss.str();
}

//---------------------------------------------------------------------
//【函数名称】 export_layer
//【函数功能】 导出单个层的信息到输出流
//【参数】
//     - os: 输出参数，输出流对象
//     - layer: 输入参数，要导出的层对象
//【返回值】 无
//【开发者及日期】 李翔宇 2025.7.25
//【更改记录】
//---------------------------------------------------------------------
void Exporter::ExportLayer(std::ostream& os, const Layer& layer) {
    os << "# Layer: " << layer.GetID() 
       << " Neurons: " << layer.GetNeuronSize() 
       << " Inputs: " << (layer.GetNeuronSize() > 0 ? layer[0].GetWeights().size() - 1 : 0) 
       << "\n";
    
    // 导出层内神经元
    for (size_t i = 0; i < layer.GetNeuronSize(); ++i) {
        ExportNeuron(os, layer[i]);
        os << "\n";
    }
}

//---------------------------------------------------------------------
//【函数名称】 export_neuron
//【函数功能】 导出单个神经元的信息到输出流
//【参数】
//     - os: 输出参数，输出流对象
//     - neuron: 输入参数，要导出的神经元对象
//【返回值】 无
//【输出格式】 
//     ID Bias: [bias] Weights: [w1],[w2],...,[wn]
//【开发者及日期】 李翔宇 2025.7.25
//【更改记录】
//---------------------------------------------------------------------
void Exporter::ExportNeuron(std::ostream& os, const Neuron& neuron) {
    // 导出神经元元数据
    os << neuron.GetID() << " ";
    os << "Bias: " << neuron.GetBias() << " ";
    
    // 导出权重
    const auto& weights = neuron.GetWeights();
    os << "Weights: ";
    for (size_t i = 0; i < weights.size(); ++i) {
        if (i > 0) os << ",";
        os << weights[i];
    }
}