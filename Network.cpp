//---------------------------------------------------------------------
//【文件名】 Network.cpp
//【功能模块和目的】 实现神经网络类
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------

#include "Network.hpp"

#include <algorithm>

using namespace std; 


//---------------------------------------------------------------------
//【函数名称】 GetOutputs
//【函数功能】 获取网络输出向量
//【参数】 无
//【返回值】 const std::vector<double>&: 输出向量的常量引用
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
const std::vector<double>& Network::GetOutputs() const {
    return Outputs; 
}

//---------------------------------------------------------------------
//【函数名称】 IsValidInputs
//【函数功能】 验证输入向量尺寸是否符合层要求
//【参数】 
//     - inputs (输入参数): 待验证的输入向量
//【返回值】 bool: 输入是否有效
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
bool Network::IsValidInputs(const vector<double>& Inputs) const {
    if (m_layers.empty()) return false;
    return m_layers[0]->GetNeuronSize() == Inputs.size();
}

//---------------------------------------------------------------------
//【函数名称】 Transform
//【函数功能】 执行层计算并返回输出向量
//【参数】 无
//【返回值】 std::vector<double>: 本层输出向量
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
vector<double> Network::Transform() const {
    if (m_layers.empty()) return {};
    
    vector<double> currentValues = Inputs;
    
    for (size_t layerIdx = 0; layerIdx < m_layers.size(); ++layerIdx) {
        const auto& layer = m_layers[layerIdx];
        vector<double> layerOutput;
        
        // 特殊处理输入层
        if (layerIdx == 0) {
            for (size_t i = 0; i < layer->GetNeuronSize(); ++i) {
                const auto& neuron = layer->GetNeuron(i);
                double output = neuron.Calculate({currentValues[i]});
                layerOutput.push_back(output);
            }
        } 
        // 处理隐藏层和输出层
        else {
            for (size_t i = 0; i < layer->GetNeuronSize(); ++i) {
                const auto& neuron = layer->GetNeuron(i);
                if (neuron.DendriteSize() != currentValues.size()) {
                    throw runtime_error("Input dimension mismatch at layer " + 
                                  to_string(layerIdx) + " neuron " + to_string(i));
                }
                double output = neuron.Calculate(currentValues);
                layerOutput.push_back(output);
            }
        }
        
        currentValues = layerOutput;
    }
    
    return currentValues;
}

//---------------------------------------------------------------------
//【函数名称】 Network (构造函数)
//【函数功能】 创建神经网络对象并初始化网络ID
//【参数】 
//     - network_id (输入参数): 网络标识符
//【返回值】 无
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
Network::Network(const std::string& network_id)
    : m_id(network_id){
    //空
}

//---------------------------------------------------------------------
//【函数名称】 GetLayerCount
//【函数功能】 获取网络中层(Layer)的数量
//【参数】 无
//【返回值】 size_t: 网络中层(Layer)的数量
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
size_t Network::GetLayerCount() const noexcept {
    return m_layers.size();
}

//---------------------------------------------------------------------
//【函数名称】 GetLayer (const版本)
//【函数功能】 获取指定索引的层常量引用
//【参数】 
//     - index (输入参数): 层索引
//【返回值】 const Layer&: 指定层的常量引用
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
const Layer& Network::GetLayer(size_t index) const {
    if (index >= m_layers.size()) {
        throw std::out_of_range("Layer index out of range");
    }
    return *m_layers[index];
}

//---------------------------------------------------------------------
//【函数名称】 GetLayer (非const版本)
//【函数功能】 获取指定索引的层引用
//【参数】 
//     - index (输入参数): 层索引
//【返回值】 Layer&: 指定层的引用
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
Layer& Network::GetLayer(size_t index) {
    return const_cast<Layer&>(static_cast<const Network*>(this)->GetLayer(index));
}

//---------------------------------------------------------------------
//【函数名称】 AddLayer
//【函数功能】 向网络中添加新层(使用移动语义)
//【参数】 
//     - layer (输入参数): 要添加的层对象(unique_ptr)
//【返回值】 无
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
void Network::AddLayer(std::unique_ptr<Layer> layer) {
    layer->SetLayerIndex(m_layers.size()); // 确保层索引正确设置
    layer->SetNetworkContext(this, m_layers.size());
    m_layers.push_back(std::move(layer));
}

//---------------------------------------------------------------------
//【函数名称】 GetLayerSize
//【函数功能】 获取网络中层(Layer)的数量(同GetLayerCount)
//【参数】 无
//【返回值】 size_t: 网络中层(Layer)的数量
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
size_t Network::GetLayerSize() const noexcept{
    return m_layers.size();
}

//---------------------------------------------------------------------
//【函数名称】 GetID
//【函数功能】 获取网络标识符
//【参数】 无
//【返回值】 const std::string&: 网络ID
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
const std::string& Network::GetID() const noexcept{
    return m_id;
}

//---------------------------------------------------------------------
//【函数名称】 forward
//【函数功能】 执行网络的前向传播计算
//【参数】 
//     - inputs (输入参数): 输入向量
//【返回值】 std::vector<double>: 网络最终输出向量
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
void Network::Forward(const vector<double>& inputs) {
    AnnBaseClass::Forward(inputs);
}

//---------------------------------------------------------------------
//【函数名称】 operator[] (非const版本)
//【函数功能】 获取指定索引的层引用
//【参数】 
//     - index (输入参数): 层索引
//【返回值】 Layer&: 指定层的引用
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
Layer& Network::operator[](size_t index){
    if (index >= m_layers.size()){
        throw std::out_of_range("Layer index out of range");
    }
    return *m_layers[index];
}

//---------------------------------------------------------------------
//【函数名称】 operator[] (const版本)
//【函数功能】 获取指定索引的层常量引用
//【参数】 
//     - index (输入参数): 层索引
//【返回值】 const Layer&: 指定层的常量引用
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
const Layer& Network::operator[](size_t index) const{
    if (index >= m_layers.size()){
        throw std::out_of_range("Layer index out of range");
    }
    return *m_layers[index];  // 解引用 unique_ptr 获取 Layer 对象
}

//---------------------------------------------------------------------
//【函数名称】 RemoveLayer
//【函数功能】 移除指定索引的层及其所有相关连接
//【参数】 
//     - index (输入参数): 要移除的层索引
//【返回值】 无
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
void Network::RemoveLayer(size_t index) {
    if (index >= m_layers.size()) {
        throw std::out_of_range("Layer index out of range");
    }
    
    // 设置回调函数
    auto removeConnections = [this](size_t from_layer, size_t from_neuron, 
                                  size_t to_layer, size_t to_neuron) {
        if (to_layer < m_layers.size()) {
            try {
                m_layers[to_layer]->GetNeuron(to_neuron)
                    .Remove_incoming_connection(from_layer, from_neuron);
            } catch (...) {
                // 忽略无效索引
            }
        }
    };
    
    // 删除层中所有神经元
    auto& layer = *m_layers[index];
    for (int i = layer.GetNeuronSize()-1; i >= 0; --i) {
        layer.RemoveNeuron(i, removeConnections, removeConnections);
    }
    
    // 删除层本身
    m_layers.erase(m_layers.begin() + index);
    
    // 更新剩余层的索引
    for (size_t i = index; i < m_layers.size(); ++i) {
        m_layers[i]->SetLayerIndex(i);
    }
}

//---------------------------------------------------------------------
//【函数名称】 Clone
//【函数功能】 克隆当前网络对象
//【参数】 无
//【返回值】 Network*: 克隆后的网络对象指针
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
Network* Network::Clone() const{
    throw std::runtime_error("Network cloning not supported");
}

//---------------------------------------------------------------------
//【函数名称】 GetLayers
//【函数功能】 获取网络中所有层的常量引用
//【参数】 无
//【返回值】 const std::vector<std::unique_ptr<Layer>>&: 层集合的常量引用
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
const std::vector<std::unique_ptr<Layer>>& Network::GetLayers() const {
    return m_layers;
}

//---------------------------------------------------------------------
//【函数名称】 clear
//【函数功能】 清空网络中的所有层(保留网络ID)
//【参数】 无
//【返回值】 无
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
void Network::Clear() noexcept{
    m_layers.clear();  // 清空所有层
}

//---------------------------------------------------------------------
//【函数名称】 SetID
//【函数功能】 设置网络标识符
//【参数】 
//     - new_id (输入参数): 新的网络ID
//【返回值】 无
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
void Network::SetID(const std::string& new_id) {
    if (new_id.empty()) {
        throw std::invalid_argument("Network ID cannot be empty");
    }
    m_id = new_id;
}

//---------------------------------------------------------------------
//【函数名称】 GetParentNetwork
//【函数功能】 获取当前网络的父网络指针（用于支持嵌套网络结构）
//【参数】 无
//【返回值】 Network*: 当前网络自身的指针（实现简单父网络访问）
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
Network* Network::GetParentNetwork() { 
    return this; 
}

//---------------------------------------------------------------------
//【函数名称】 GetCurrentLayerIndex
//【函数功能】 获取当前层索引
//【参数】 无
//【返回值】 size_t: 当前层索引
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
size_t Network::GetCurrentLayerIndex() const noexcept {
    return m_current_layer_index;
}

//---------------------------------------------------------------------
//【函数名称】 IsValid
//【函数功能】 检查网络是否有效(非空、无环、全连接)
//【参数】 无
//【返回值】 bool: 网络是否有效
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
bool Network::IsValid() const {
    // 检查网络是否为空
    if (m_layers.empty()) {
        return false;
    }
    
    // 检查是否有环
    if (HasCycles()) {
        return false;
    }
    
    // 检查所有神经元是否都参与数据传递
    if (!IsAllNeuronsConnected()) {
        return false;
    }
    
    return true;
}

//---------------------------------------------------------------------
//【函数名称】 has_cycles
//【函数功能】 检查网络中是否存在环
//【参数】 无
//【返回值】 bool: 是否存在环
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
bool Network::HasCycles() const {
    if (m_layers.empty()) return false;
    
    // 创建访问标记数组
    size_t total_neurons = 0;
    std::vector<std::vector<bool>> visited;
    std::vector<std::vector<bool>> recursion_stack;
    
    for (const auto& layer : m_layers) {
        visited.emplace_back(layer->GetNeuronSize(), false);
        recursion_stack.emplace_back(layer->GetNeuronSize(), false);
    }
    
    // 对每个神经元进行DFS检查
    for (size_t l = 0; l < m_layers.size(); ++l) {
        for (size_t n = 0; n < m_layers[l]->GetNeuronSize(); ++n) {
            if (HasCyclesDfs(l, n, visited[l], recursion_stack[l])) {
                return true;
            }
        }
    }
    
    return false;
}

//---------------------------------------------------------------------
//【函数名称】 HasCyclesDfs
//【函数功能】 使用深度优先搜索检查指定神经元是否在环中(内部辅助函数)
//【参数】 
//     - layer_idx (输入参数): 层索引
//     - neuron_idx (输入参数): 神经元索引
//     - visited (输入输出参数): 访问标记数组
//     - recursion_stack (输入输出参数): 递归栈标记数组
//【返回值】 bool: 是否检测到环
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
bool Network::HasCyclesDfs(size_t layer_idx, size_t neuron_idx, 
                           std::vector<bool>& visited, 
                           std::vector<bool>& recursion_stack) const {
    if (!visited[neuron_idx]) {
        // 标记当前神经元为已访问和在递归栈中
        visited[neuron_idx] = true;
        recursion_stack[neuron_idx] = true;
        
        // 获取当前神经元的所有输出连接
        const auto& neuron = m_layers[layer_idx]->GetNeuron(neuron_idx);
        const auto& connections = neuron.GetOutgoingConnections();
        
        for (const auto& conn : connections) {
            size_t to_layer = std::get<0>(conn);
            size_t to_neuron = std::get<1>(conn);
            
            // 检查连接是否有效
            if (to_layer >= m_layers.size() || 
                to_neuron >= m_layers[to_layer]->GetNeuronSize()) {
                continue;
            }
            
            // 如果目标神经元在递归栈中，说明有环
            if (to_layer == layer_idx&& recursion_stack[to_neuron]) {
                return true;
            }
            
            // 递归检查
            if (!visited[to_neuron] && 
                HasCyclesDfs(to_layer, to_neuron, 
                              visited, recursion_stack)) {
                return true;
            }
        }
    }
    
    // 从递归栈中移除当前神经元
    recursion_stack[neuron_idx] = false;
    return false;
}

//---------------------------------------------------------------------
//【函数名称】 IsAllNeuronsConnected
//【函数功能】 检查所有神经元是否都参与数据传递(从输入可达且可达输出)
//【参数】 无
//【返回值】 bool: 是否所有神经元都连通
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
bool Network::IsAllNeuronsConnected() const {
    if (m_layers.empty()) return false;
    
    // 创建访问标记数组
    std::vector<std::vector<bool>> reachable_from_input(m_layers.size());
    std::vector<std::vector<bool>> can_reach_output(m_layers.size());
    
    for (size_t l = 0; l < m_layers.size(); ++l) {
        reachable_from_input[l].resize(m_layers[l]->GetNeuronSize(), false);
        can_reach_output[l].resize(m_layers[l]->GetNeuronSize(), false);
    }
    
    // 标记输入层神经元为可到达
    for (size_t n = 0; n < m_layers[0]->GetNeuronSize(); ++n) {
        reachable_from_input[0][n] = true;
    }
    
    // 前向传播标记可到达的神经元
    for (size_t l = 0; l < m_layers.size(); ++l) {
        for (size_t n = 0; n < m_layers[l]->GetNeuronSize(); ++n) {
            if (reachable_from_input[l][n]) {
                const auto& neuron = m_layers[l]->GetNeuron(n);
                const auto& connections = neuron.GetOutgoingConnections();
                
                for (const auto& conn : connections) {
                    size_t to_layer = std::get<0>(conn);
                    size_t to_neuron = std::get<1>(conn);
                    
                    if (to_layer < m_layers.size() && 
                        to_neuron < m_layers[to_layer]->GetNeuronSize()) {
                        reachable_from_input[to_layer][to_neuron] = true;
                    }
                }
            }
        }
    }
    
    // 标记输出层神经元为可到达输出
    size_t last_layer = m_layers.size() - 1;
    for (size_t n = 0; n < m_layers[last_layer]->GetNeuronSize(); ++n) {
        can_reach_output[last_layer][n] = true;
    }
    
    // 反向传播标记可到达输出的神经元
    for (int l = m_layers.size() - 1; l >= 0; --l) {
        for (size_t n = 0; n < m_layers[l]->GetNeuronSize(); ++n) {
            const auto& neuron = m_layers[l]->GetNeuron(n);
            const auto& connections = neuron.GetOutgoingConnections();
            
            for (const auto& conn : connections) {
                size_t to_layer = std::get<0>(conn);
                size_t to_neuron = std::get<1>(conn);
                
                if (to_layer < m_layers.size() && 
                    to_neuron < m_layers[to_layer]->GetNeuronSize() && 
                    can_reach_output[to_layer][to_neuron]) {
                    can_reach_output[l][n] = true;
                }
            }
        }
    }
    
    // 检查所有神经元是否既可以从输入到达，又可以到达输出
    for (size_t l = 0; l < m_layers.size(); ++l) {
        for (size_t n = 0; n < m_layers[l]->GetNeuronSize(); ++n) {
            if (!reachable_from_input[l][n] || !can_reach_output[l][n]) {
                return false;
            }
        }
    }
    
    return true;
}

//---------------------------------------------------------------------
//【函数名称】 insert_layer
//【函数功能】 在指定位置插入新层
//【参数】 
//     - position (输入参数): 要插入的位置
//     - layer (输入参数): 要插入的层对象(unique_ptr)
//【返回值】 无
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
void Network::InsertLayer(size_t position, std::unique_ptr<Layer> layer) {
    if (position > m_layers.size()) {
        throw std::out_of_range("Invalid layer position");
    }
    m_layers.insert(m_layers.begin() + position, std::move(layer));
    
    // 更新各层的索引
    for (size_t i = 0; i < m_layers.size(); ++i) {
        m_layers[i]->SetLayerIndex(i);
        m_layers[i]->SetNetworkContext(this, i);
    }
}