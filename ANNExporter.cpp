//---------------------------------------------------------------------
//【文件名】 ANNExporter.cpp
//【功能模块和目的】 导出神经网络结构和参数到文件或字符串 --.ANN专用
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------

#include "ANNExporter.hpp"
#include "Network.hpp"
#include "Layer.hpp"
#include "Neuron.hpp"

#include <fstream>
#include <sstream>
#include <iomanip>
#include <stdexcept>
#include <algorithm>

//---------------------------------------------------------------------
//【函数名称】 exportToFile
//【函数功能】 将神经网络结构和参数导出到指定文件中
//【参数】 
//     - filename: 输入参数，目标文件名
//     - network: 输入参数，要导出的神经网络对象
//【返回值】 无
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------
void ANNExporter::ExportToFile(const std::string& filename, const Network& network) {
    std::ofstream file(filename);
    if (!file) {
        throw std::runtime_error("Failed to open file: " + filename);
    }
    file << ExportToString(network);
}

//---------------------------------------------------------------------
//【函数名称】 exportToString
//【函数功能】 将神经网络结构和参数导出为字符串格式
//【参数】 
//     - network: 输入参数，要导出的神经网络对象
//【返回值】 std::string 包含神经网络结构和参数的字符串
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------
std::string ANNExporter::ExportToString(const Network& network) {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(6); // 设置浮点数精度
    // 构建神经元ID映射表(处理删除的神经元)
    std::map<size_t, size_t> neuronIdMap;
    BuildNeuronIdMap(network, neuronIdMap);
    // 导出网络元数据
    ExportNetworkMetadata(oss, network);
    // 导出所有神经元
    ExportNeurons(oss, network);
    // 导出层结构
    ExportLayers(oss, network, neuronIdMap);
    // 导出连接关系
    ExportConnections(oss, network, neuronIdMap);
    return oss.str();
}

//---------------------------------------------------------------------
//【函数名称】 buildNeuronIdMap
//【函数功能】 构建神经元ID映射表，处理被删除的神经元
//【参数】 
//     - network: 输入参数，神经网络对象
//     - neuronIdMap: 输出参数，存储原始神经元索引到连续全局ID的映射
//【返回值】 无
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------
void ANNExporter::BuildNeuronIdMap(const Network& network, 
                                 std::map<size_t, size_t>& neuronIdMap) {
    size_t globalId = 0;
    for (size_t l = 0; l < network.GetLayerSize(); ++l) {
        const auto& layer = network[l];
        for (size_t n = 0; n < layer.GetNeuronSize(); ++n) {
            // 建立原始神经元索引到连续全局ID的映射
            neuronIdMap[globalId] = globalId;
            globalId++;
        }
    }
}

//---------------------------------------------------------------------
//【函数名称】 exportNetworkMetadata
//【函数功能】 导出网络元数据到输出流
//【参数】 
//     - os: 输出参数，输出流对象
//     - network: 输入参数，神经网络对象
//【返回值】 无
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------
void ANNExporter::ExportNetworkMetadata(std::ostream& os, const Network& network) {
    os << "G " << network.GetID() << "\n";
}

//---------------------------------------------------------------------
//【函数名称】 exportNeurons
//【函数功能】 导出所有神经元信息到输出流
//【参数】 
//     - os: 输出参数，输出流对象
//     - network: 输入参数，神经网络对象
//【返回值】 无
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------
void ANNExporter::ExportNeurons(std::ostream& os, const Network& network) {
    // 遍历所有层和神经元
    for (size_t l = 0; l < network.GetLayerSize(); ++l) {
        const auto& layer = network[l];
        for (size_t n = 0; n < layer.GetNeuronSize(); ++n) {
            const auto& neuron = layer.GetNeuron(n);
            
            // 确定激活函数类型
            int activationFunc = 0; // 默认为linear
            if (dynamic_cast<const SigmoidActivation*>(&neuron.GetActivationFunction())) {
                activationFunc = 1;
            }
            else if (dynamic_cast<const TanhActivation*>(&neuron.GetActivationFunction())) {
                activationFunc = 2;
            }
            else if (dynamic_cast<const ReLUActivation*>(&neuron.GetActivationFunction())) {
                activationFunc = 3;
            }
            
            // 导出神经元信息
            os << "N " << neuron.GetBias() << " " << activationFunc << "\n";
        }
    }
}

//---------------------------------------------------------------------
//【函数名称】 exportLayers
//【函数功能】 导出层结构信息到输出流
//【参数】 
//     - os: 输出参数，输出流对象
//     - network: 输入参数，神经网络对象
//     - neuronIdMap: 输入参数，神经元ID映射表
//【返回值】 无
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------
void ANNExporter::ExportLayers(std::ostream& os, const Network& network, 
                             const std::map<size_t, size_t>& neuronIdMap) {
    size_t neuronCount = 0;
    for (size_t l = 0; l < network.GetLayerSize(); ++l) {
        const auto& layer = network[l];
        if (layer.GetNeuronSize() == 0) continue;
        
        size_t minId = neuronCount;
        size_t maxId = neuronCount + layer.GetNeuronSize() - 1;
        os << "L " << minId << " " << maxId << "\n";
        
        neuronCount += layer.GetNeuronSize();
    }
}

//---------------------------------------------------------------------
//【函数名称】 exportConnections
//【函数功能】 导出所有连接关系到输出流
//【参数】 
//     - os: 输出参数，输出流对象
//     - network: 输入参数，神经网络对象
//     - neuronIdMap: 输入参数，神经元ID映射表
//【返回值】 无
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------
void ANNExporter::ExportConnections(std::ostream& os, const Network& network,
                                  const std::map<size_t, size_t>& neuronIdMap) {
    // 首先处理输入连接(源神经元ID为-1的情况)
    for (size_t l = 0; l < network.GetLayerSize(); ++l) {
        const auto& layer = network[l];

        for (size_t n = 0; n < layer.GetNeuronSize(); ++n) {
            const auto& neuron = layer.GetNeuron(n);

            if (neuron.Incoming_GetConnectionCount() > 0) {
                const auto& incoming = neuron.Get_incoming_connections();
                
                for (const auto& conn : incoming) {
                    if (conn.first == SIZE_MAX) { // 表示输入连接
                        size_t globalId = 0;
                        // 计算目标神经元的全局ID
                        for (size_t prevL = 0; prevL < l; ++prevL) {
                            globalId += network[prevL].GetNeuronSize();
                        }
                        globalId += n;
                        
                        // 导出输入连接(权重默认为1.0)
                        os << "S -1 " << globalId << " 1.0\n";
                    }
                }
            }
        }
    }
    
    // 处理层间连接
    size_t fromGlobalOffset = 0;
    for (size_t fromLayerIdx = 0; fromLayerIdx < network.GetLayerSize(); ++fromLayerIdx) {
        const auto& fromLayer = network[fromLayerIdx];
        
        for (size_t fromNeuronIdx = 0; fromNeuronIdx < fromLayer.GetNeuronSize(); ++fromNeuronIdx) {
            const auto& fromNeuron = fromLayer.GetNeuron(fromNeuronIdx);
            const auto& connections = fromNeuron.GetOutgoingConnections();
            
            for (const auto& conn : connections) {
                size_t toLayerIdx = std::get<0>(conn);
                size_t toNeuronIdx = std::get<1>(conn);
                double weight = std::get<2>(conn);
                
                // 计算源神经元全局ID
                size_t fromGlobalId = fromGlobalOffset + fromNeuronIdx;
                
                // 计算目标神经元全局ID
                size_t toGlobalId = 0;
                for (size_t l = 0; l < toLayerIdx; ++l) {
                    toGlobalId += network[l].GetNeuronSize();
                }
                toGlobalId += toNeuronIdx;
                
                // 导出连接
                os << "S " << fromGlobalId << " " << toGlobalId << " " << weight << "\n";
            }
        }
        
        fromGlobalOffset += fromLayer.GetNeuronSize();
    }
    
    // 处理输出连接(目标神经元ID为-1的情况)
    for (size_t l = 0; l < network.GetLayerSize(); ++l) {
        const auto& layer = network[l];

        for (size_t n = 0; n < layer.GetNeuronSize(); ++n) {
            const auto& neuron = layer.GetNeuron(n);

            if (neuron.Outgoing_GetConnectionCount() > 0) {
                const auto& outgoing = neuron.GetOutgoingConnections();

                for (const auto& conn : outgoing) {
                    if (std::get<0>(conn) == SIZE_MAX) { // 表示输出连接
                        size_t globalId = 0;
                        // 计算源神经元的全局ID
                        for (size_t prevL = 0; prevL < l; ++prevL) {
                            globalId += network[prevL].GetNeuronSize();
                        }
                        globalId += n;
                        
                        // 导出输出连接(权重默认为1.0)
                        os << "S " << globalId << " -1 1.0\n";
                    }
                }
            }
        }
    }
}