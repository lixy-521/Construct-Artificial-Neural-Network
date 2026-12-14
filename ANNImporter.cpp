#include "ANNImporter.hpp"

#include <sstream>
#include <algorithm>
#include <stdexcept>
#include <iostream>

//---------------------------------------------------------------------
//【函数名称】 ImportFromFile
//【函数功能】 从文件导入网络配置到现有网络对象
//【参数】 
//     - filename [输入]: 要导入的配置文件路径
//     - network [输出]: 要导入到的网络对象
//【返回值】 ImportResult: 导入结果状态码
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------
ImportResult ANNImporter::ImportFromFile(const std::string& filename, Network& network) const {
    try {
        // 使用基类的ReadFileToString方法读取文件内容
        std::string fileContent = ReadFileToString(filename);
        return ImportFromString(fileContent, network);
    } 
    catch (const std::exception& e) {
        std::cerr << "文件导入错误: " << e.what() << std::endl;
        return ImportResult::FILE_ERROR;
    }
}

//---------------------------------------------------------------------
//【函数名称】 ImportFromFile
//【函数功能】 从文件创建并导入新网络对象
//【参数】 
//     - filename [输入]: 要导入的配置文件路径
//【返回值】 Network: 新创建的网络对象
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------
std::unique_ptr<Network> ANNImporter::ImportFromFile(const std::string& filename) const {
    auto network = std::make_unique<Network>();
    auto result = ImportFromFile(filename, *network);
    if (result != ImportResult::OK) {
        throw std::runtime_error("Failed to import network from file");
    }
    return network;
}

//---------------------------------------------------------------------
//【函数名称】 ImportFromString
//【函数功能】 从字符串配置导入网络到现有网络对象
//【参数】 
//     - config [输入]: 包含网络配置的字符串
//     - network [输出]: 要导入到的网络对象
//【返回值】 ImportResult: 导入结果状态码
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------
ImportResult ANNImporter::ImportFromString(const std::string& config, Network& network) const {
    try {
        network.Clear(); // 清空现有网络
        
        std::vector<Neuron> neurons;
        std::vector<Layer> layers;
        std::string networkName = "ImportedNetwork";
        size_t neuronCount = 0;
        
        std::istringstream iss(config);
        std::string line;
        
        while (std::getline(iss, line)) {
            if (line.empty() || line[0] == '#') {
                continue;
            }
            
            ParseLine(line, neurons, layers, networkName);
        }
        
        // 验证网络
        auto validateResult = ValidateNetwork(layers);
        if (validateResult != ImportResult::OK) {
            return validateResult;
        }
        
        // 构建连接
        BuildConnections(layers);
        
        // 设置网络名称
        network.SetID(networkName);
        
        // 添加层到网络
        for (auto& layer : layers) {
            network.AddLayer(std::make_unique<Layer>(std::move(layer)));
        }
        
        return ImportResult::OK;
    } 
    catch (const std::exception&) {
        return ImportResult::FORMAT_ERROR;
    }
}

//---------------------------------------------------------------------
//【函数名称】 ImportFromString
//【函数功能】 从字符串配置创建并导入新网络对象
//【参数】 
//     - config [输入]: 包含网络配置的字符串
//【返回值】 Network: 新创建的网络对象
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------
std::unique_ptr<Network> ANNImporter::ImportFromString(const std::string& config) const {
    auto network = std::make_unique<Network>();
    auto result = ImportFromString(config, *network);
    if (result != ImportResult::OK) {
        throw std::runtime_error("Failed to import network from string");
    }
    return network;
}
//---------------------------------------------------------------------
//【函数名称】 ParseLine
//【函数功能】 解析单行网络配置
//【参数】 
//     - line [输入]: 要解析的配置行
//     - neurons [输出]: 神经元集合
//     - layers [输出]: 层集合
//     - networkName [输出]: 网络名称
//【返回值】 无
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------
void ANNImporter::ParseLine(const std::string& line, 
                          std::vector<Neuron>& neurons,
                          std::vector<Layer>& layers,
                          std::string& networkName) const {
    std::istringstream iss(line);
    char type;
    iss >> type;

    switch (type) {
        case 'G': // Network name
            iss >> networkName;
            break;
            
        case 'N': { // Neuron
            double bias;
            int activationFunc;
            iss >> bias >> activationFunc;

            Neuron neuron;
            neuron.SetBias(bias);
            neuron.SetID(std::to_string(neurons.size()));

            // 设置激活函数
            switch (activationFunc) {
                case 1:
                    neuron.SetActivationFunction(std::make_unique<SigmoidActivation>());
                    break;
                case 2:
                    neuron.SetActivationFunction(std::make_unique<TanhActivation>());
                    break;
                case 3:
                    neuron.SetActivationFunction(std::make_unique<ReLUActivation>());
                    break;
                default:
                    neuron.SetActivationFunction(std::make_unique<LinearActivation>());
            }

            neurons.push_back(std::move(neuron));
            break;
        }

        case 'L':
        { // Layer
            int minIdx, maxIdx;
            iss >> minIdx >> maxIdx;

            Layer layer("Layer_" + std::to_string(layers.size()));
            for (int i = minIdx; i <= maxIdx; ++i){
                layer.AddNeuron(std::move(neurons[i])); // 使用移动而非拷贝
            }

            // 自动设置输入大小（第一层为外部输入，其他层为前一层大小）
            if (layers.empty()){
                layer.SetHasExternalInput(true);
            }
            else{
                layer.SetInputSize(layers.back().GetNeuronSize());
            }

            layers.push_back(std::move(layer));
            break;
        }

        case 'S': { // Synapse
            int from, to;
            double weight;
            iss >> from >> to >> weight;

            if (from == -1) {
                // 特殊处理输入连接
                if (to >= 0 && to < static_cast<int>(layers[0].GetNeuronSize())) {
                    auto& neuron = layers[0].GetNeuron(to);
                    neuron.SetHasExternalInput(true);
                    neuron.Set_external_input_weight(weight);
                    layers[0].SetHasExternalInput(true);

                    neuron.ClearDendrites();
                    neuron.AddDendrite(weight);
                }
            } else if (from != -1 && to != -1) {
                // 查找源神经元和目标神经元
                bool fromFound = false, toFound = false;
                size_t fromLayerIdx = 0, toLayerIdx = 0;
                size_t fromNeuronIdx = 0, toNeuronIdx = 0;

                for (size_t l = 0; l < layers.size(); ++l) {
                    for (size_t n = 0; n < layers[l].GetNeuronSize(); ++n) {
                        if (layers[l].GetNeuron(n).GetID() == std::to_string(from)) {
                            fromLayerIdx = l;
                            fromNeuronIdx = n;
                            fromFound = true;
                        }
                        if (layers[l].GetNeuron(n).GetID() == std::to_string(to)) {
                            toLayerIdx = l;
                            toNeuronIdx = n;
                            toFound = true;
                        }
                    }
                }

                if (fromFound && toFound) {
                    // 添加输出连接
                    layers[fromLayerIdx].GetNeuron(fromNeuronIdx)
                        .AddConnection(toLayerIdx, toNeuronIdx, weight);

                    // 添加输入连接
                    layers[toLayerIdx].GetNeuron(toNeuronIdx)
                        .Add_incoming_connection(fromLayerIdx, fromNeuronIdx);
                }
            }
            break;
        }
            
        default:
            break;
    }
}

//---------------------------------------------------------------------
//【函数名称】 ValidateNetwork
//【函数功能】 验证网络结构有效性
//【参数】 
//     - layers [输入]: 要验证的层集合
//【返回值】 ImportResult: 验证结果状态码
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------
ImportResult ANNImporter::ValidateNetwork(const std::vector<Layer>& layers) const {
    if (layers.empty()) {
        return ImportResult::FORMAT_ERROR;
    }
    
    // 放宽输入层验证
    if (layers[0].GetNeuronSize() == 0) {
        return ImportResult::FORMAT_ERROR;
    }
    
    // 检查隐藏层输入大小是否匹配前一层神经元数量
    for (size_t i = 1; i < layers.size(); ++i) {
        if (layers[i].GetInputSize() != layers[i-1].GetNeuronSize()) {
            std::cerr << "Layer " << i << " input size mismatch. Expected: " 
                     << layers[i-1].GetNeuronSize() << ", Actual: " 
                     << layers[i].GetInputSize() << std::endl;
            return ImportResult::FORMAT_ERROR;
        }
    }
    
    return ImportResult::OK;
}

//---------------------------------------------------------------------
//【函数名称】 BuildConnections
//【函数功能】 构建网络层间连接
//【参数】 
//     - layers [输入输出]: 要构建连接的层集合
//【返回值】 无
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------
void ANNImporter::BuildConnections(std::vector<Layer>& layers) const {
    if (layers.empty()) return;

    // 输入层大小等于其神经元数量
    layers[0].SetInputSize(layers[0].GetNeuronSize());

    // 初始化输入神经元的树突
    for (size_t i = 0; i < layers[0].GetNeuronSize(); ++i) {
        auto& neuron = layers[0].GetNeuron(i);
        neuron.ClearDendrites();
        neuron.AddDendrite(neuron.Get_external_input_weight());
    }

    // 隐藏层
    for (size_t l = 1; l < layers.size(); ++l) {
        auto& layer = layers[l];
        size_t prev_layer_size = layers[l - 1].GetNeuronSize();
        layer.SetInputSize(prev_layer_size);

        for (size_t n = 0; n < layer.GetNeuronSize(); ++n) {
            auto& neuron = layer.GetNeuron(n);
            neuron.ClearDendrites();

            // 添加来自连接的树突权重
            for (size_t i = 0; i < prev_layer_size; ++i) {
                double weight = 1.0; // 默认值
                if (i < layers[l - 1].GetNeuronSize()) {
                    const auto& prev_neuron = layers[l - 1].GetNeuron(i);
                    if (prev_neuron.HasConnectionTo(l, n)) {
                        weight = prev_neuron.GetConnectionWeight(l, n);
                    }
                }
                neuron.AddDendrite(weight);
            }
        }
    }
}