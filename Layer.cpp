//---------------------------------------------------------------------
//【文件名】 Layer.cpp
//【功能模块和目的】 实现神经网络层类
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------


#include "Layer.hpp"
#include "Connection.hpp"

#include <stdexcept>
#include <numeric>
#include <algorithm>
#include <iostream>

//---------------------------------------------------------------------
//【函数名称】 Layer (构造函数)
//【函数功能】 创建神经网络层对象，初始化层ID并根据参数添加指定数量的神经元
//【参数】 
//     - layer_id (输入参数): 层标识符，若为空则自动生成
//     - neuron_count (输入参数): 需要创建的神经元数量
//     - input_size (输入参数): 每个神经元的输入连接数
//【返回值】 无
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
Layer::Layer(const std::string& layer_id, size_t neuron_count, size_t input_size)
    : m_id(layer_id.empty() ? "layer_" + std::to_string(reinterpret_cast<uintptr_t>(this)) : layer_id),
      m_input_size(input_size){
    AddNeurons(neuron_count, input_size);
}

//---------------------------------------------------------------------
//【函数名称】 IsValidInputs
//【函数功能】 验证输入向量是否与当前层的输入要求匹配
//【参数】 
//     - inputs (输入参数): 待验证的输入向量
//【返回值】 bool: 如果输入有效返回true，否则返回false
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
bool Layer::IsValidInputs(const std::vector<double>& inputs) const {
    if (m_HasExternalInput) {
        // 输入层每个神经元应接收1个外部输入
        return true; 
    } else {
        return inputs.size() == m_input_size;
    }
}
//---------------------------------------------------------------------
//【函数名称】 Transform
//【函数功能】 执行层的变换计算，根据是否有外部输入采用不同的计算方式
//【参数】 无
//【返回值】 std::vector<double>: 本层所有神经元的输出向量
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
std::vector<double> Layer::Transform() const {
    if (m_HasExternalInput) {
        std::vector<double> outputs;
        outputs.reserve(m_neurons.size());

        for (size_t i = 0; i < m_neurons.size(); ++i) {
            auto& neuron = *m_neurons[i];
            // 对于输入层神经元，直接传递对应的输入值
            double weighted_input = Inputs[i] * neuron.Get_external_input_weight();
            outputs.push_back(neuron.Calculate_with_external_input(weighted_input));
        }
        return outputs;
    } else {
        std::vector<double> outputs;
        outputs.reserve(m_neurons.size());

        for (size_t i = 0; i < m_neurons.size(); ++i) {
            auto& neuron = *m_neurons[i];
            outputs.push_back(neuron.Calculate(Inputs));
        }
        return outputs;
    }
}

//---------------------------------------------------------------------
//【函数名称】 forward
//【函数功能】 执行神经网络层的前向传播计算
//【参数】 
//     - inputs (输入参数): 输入信号向量
//【返回值】 std::vector<double>: 本层所有神经元的输出向量
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
std::vector<double> Layer::Forward(const std::vector<double>& inputs) {
    AnnBaseClass::Forward(inputs);
    return Outputs;
}


//---------------------------------------------------------------------
//【函数名称】 AddNeurons
//【函数功能】 批量向层中添加神经元
//【参数】 
//     - count (输入参数): 要添加的神经元数量
//     - input_size (输入参数): 每个神经元的输入连接数
//【返回值】 无
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
void Layer::AddNeurons(size_t count, size_t input_size){
    if (m_neurons.empty()){
        m_input_size = input_size;
    }
    else if (input_size != m_input_size){
        throw std::logic_error("All neurons in layer must have same input size");
    }

    for (size_t i = 0; i < count; ++i){
        auto neuron = std::make_unique<Neuron>();
        for (size_t j = 0; j < input_size; ++j){
            neuron->AddDendrite(1.0); // 默认权重1.0
        }
        m_neurons.push_back(std::move(neuron));
    }
}

//---------------------------------------------------------------------
//【函数名称】 size
//【函数功能】 获取当前层的神经元数量
//【参数】 无
//【返回值】 size_t: 当前层的神经元数量
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
size_t Layer::GetNeuronSize() const noexcept{
    return m_neurons.size();
}

//---------------------------------------------------------------------
//【函数名称】 GetID
//【函数功能】 获取当前层的标识符
//【参数】 无
//【返回值】 const std::string&: 当前层的ID
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
const std::string& Layer::GetID() const noexcept{
    return m_id;
}

//---------------------------------------------------------------------
//【函数名称】 ConfigureNeurons
//【函数功能】 批量配置层中的所有神经元
//【参数】 
//     - config_func (输入参数): 接收Neuron&的配置函数
//【返回值】 无
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
void Layer::ConfigureNeurons(std::function<void(Neuron& )> config_func){
    for (auto& neuron : m_neurons){
        config_func(*neuron);
    }
}

//---------------------------------------------------------------------
//【函数名称】 operator[]
//【函数功能】 访问指定索引的神经元
//【参数】 
//     - index (输入参数): 神经元索引
//【返回值】 Neuron&: 指定索引的神经元引用
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
Neuron& Layer::operator[](size_t index){
    if (index >= m_neurons.size()){
        throw std::out_of_range("Neuron index out of range");
    }
    return *m_neurons[index];
}

//---------------------------------------------------------------------
//【函数名称】 operator[]
//【函数功能】 访问指定索引的神经元
//【参数】 
//     - index (输入参数): 神经元索引
//【返回值】 Neuron&: 指定索引的神经元引用
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
const Neuron& Layer::operator[](size_t index) const{
    if (index >= m_neurons.size()){
        throw std::out_of_range("Neuron index out of range");
    }
    return *m_neurons[index];
}

//---------------------------------------------------------------------
//【函数名称】 GetNeurons
//【函数功能】 获取层中所有神经元的常量引用
//【参数】 无
//【返回值】 const std::vector<std::unique_ptr<Neuron>>&: 神经元集合的常量引用
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
const std::vector<std::unique_ptr<Neuron>>& Layer::GetNeurons() const noexcept{
    return m_neurons;
}

//---------------------------------------------------------------------
//【函数名称】 AddNeuron
//【函数功能】 向层中添加单个神经元(重载版本1)
//【参数】 
//     - input_size (输入参数): 神经元的输入连接数
//【返回值】 无
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
void Layer::AddNeuron(size_t input_size){
    AddNeurons(1, input_size); // 复用现有的批量添加函数
}

//---------------------------------------------------------------------
//【函数名称】 AddNeuron
//【函数功能】 向层中添加单个神经元(重载版本2)
//【参数】 
//     - neuron (输入参数): 要添加的神经元对象(右值引用)
//【返回值】 无
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
void Layer::AddNeuron(Neuron&& neuron){
    if (!m_neurons.empty() && neuron.DendriteSize() != m_input_size){
        throw std::logic_error("Neuron input size doesn't match layer input size");
    }

    auto neuron_ptr = std::make_unique<Neuron>(std::move(neuron));
    if (m_neurons.empty()){
        m_input_size = neuron_ptr->DendriteSize();
    }
    m_neurons.push_back(std::move(neuron_ptr));
}

//---------------------------------------------------------------------
//【函数名称】 GetNeuron
//【函数功能】 获取指定索引的神经元引用
//【参数】 
//     - index (输入参数): 神经元索引
//【返回值】 Neuron&: 指定索引的神经元引用
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
Neuron& Layer::GetNeuron(size_t index){
    if (index >= m_neurons.size()){
        throw std::out_of_range("Neuron index out of range");
    }
    return *m_neurons[index];
}

//---------------------------------------------------------------------
//【函数名称】 GetNeuron
//【函数功能】 获取指定索引的神经元引用
//【参数】 
//     - index (输入参数): 神经元索引
//【返回值】 Neuron&: 指定索引的神经元引用
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
const Neuron& Layer::GetNeuron(size_t index) const{
    if (index >= m_neurons.size()){
        throw std::out_of_range("Neuron index out of range");
    }
    return *m_neurons[index];
}

//---------------------------------------------------------------------
//【函数名称】 AddOutgoingConnection
//【函数功能】 添加输出连接
//【参数】 
//     - conn (输入参数): 要添加的连接对象(unique_ptr)
//【返回值】 无
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
void Layer::AddOutgoingConnection(std::unique_ptr<Connection> conn){
    m_outgoingConnections.push_back(std::move(conn));
}

//---------------------------------------------------------------------
//【函数名称】 AddIncomingConnection
//【函数功能】 添加输入连接
//【参数】 
//     - conn (输入参数): 要添加的连接对象(unique_ptr)
//【返回值】 无
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
void Layer::AddIncomingConnection(std::unique_ptr<Connection> conn){
    m_incomingConnections.push_back(std::move(conn));
}

//---------------------------------------------------------------------
//【函数名称】 SetLayerIndex
//【函数功能】 设置当前层在网络中的索引位置
//【参数】 index [输入] - 要设置的层索引值（基于0的索引位置）
//【返回值】 无
//【开发者及日期】 未填写
//【更改记录】 
//---------------------------------------------------------------------
void Layer::SetLayerIndex(size_t index) { 
    m_layer_index = index; 
}

//---------------------------------------------------------------------
//【函数名称】 GetLayerIndex
//【函数功能】 获取当前层在网络中的索引位置
//【参数】 无
//【返回值】 size_t - 当前层在网络中的索引值（基于0的索引位置）
//【开发者及日期】 未填写
//【更改记录】 
//---------------------------------------------------------------------
size_t Layer::GetLayerIndex() const { 
    return m_layer_index; 
}

//---------------------------------------------------------------------
//【函数名称】 RemoveOutgoingConnectionsTo
//【函数功能】 移除所有指向目标层的输出连接
//【参数】 
//     - targetLayer (输入参数): 目标层指针
//【返回值】 无
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
void Layer::RemoveOutgoingConnectionsTo(Layer *targetLayer){
    // 实现删除所有指向 targetLayer 的输出连接
    // 假设你有一个存储输出连接的容器
    auto it = m_outgoingConnections.begin();
    while (it != m_outgoingConnections.end()){
        if ((*it)->GetTargetLayer() == targetLayer){
            it = m_outgoingConnections.erase(it);
        }
        else{
            ++it;
        }
    }
}

//---------------------------------------------------------------------
//【函数名称】 RemoveIncomingConnectionsFrom
//【函数功能】 移除所有来自源层的输入连接
//【参数】 
//     - sourceLayer (输入参数): 源层指针
//【返回值】 无
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
void Layer::RemoveIncomingConnectionsFrom(Layer *sourceLayer){
    // 实现删除所有来自 sourceLayer 的输入连接
    auto it = m_incomingConnections.begin();
    while (it != m_incomingConnections.end()){
        if ((*it)->GetSourceLayer() == sourceLayer){
            it = m_incomingConnections.erase(it);
        }
        else{
            ++it;
        }
    }
}

//---------------------------------------------------------------------
//【函数名称】 UpdateConnectionIndices
//【函数功能】 更新连接索引(当移除神经元后调用)
//【参数】 
//     - removed_index (输入参数): 被移除的神经元索引
//【返回值】 无
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
void Layer::UpdateConnectionIndices(size_t removed_index){
    // 更新输入连接的目标索引
    for (auto& conn : m_incomingConnections){
        size_t tarGetIDx = conn->GetTargetNeuronIndex();
        if (tarGetIDx > removed_index){
            conn->SetTargetNeuronIndex(tarGetIDx - 1);
        }
    }

    // 更新神经元的输出连接索引
    for (size_t i = 0; i < m_neurons.size(); ++i){
        auto& neuron = *m_neurons[i];
        auto conn_info = neuron.GetOutgoingConnections();
        neuron.Clear_outgoing_connections(); // 先清空所有

        // 重新添加更新后的连接
        for (const auto& conn : conn_info){
            size_t to_layer = std::get<0>(conn);
            size_t to_neuron = std::get<1>(conn);
            double weight = std::get<2>(conn);

            if (to_layer == GetLayerIndex() && to_neuron > removed_index){
                // 如果是同一层且在被删除神经元之后，调整索引
                neuron.AddConnection(to_layer, to_neuron - 1, weight);
            }
            else{
                // 保持原连接
                neuron.AddConnection(to_layer, to_neuron, weight);
            }
        }
    }

    // 更新输出连接的源索引（如果是同一层）
    for (auto& conn : m_outgoingConnections){
        if (conn->GetSourceLayerIndex() == GetLayerIndex() &&
            conn->GetSourceNeuronIndex() > removed_index){
            conn->SetSourceNeuronIndex(conn->GetSourceNeuronIndex() - 1);
        }
    }
}

//---------------------------------------------------------------------
//【函数名称】 CleanupConnections
//【函数功能】 清理无效的输入连接（目标神经元索引超出范围的连接）
//【参数】 无
//【返回值】 无
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
void Layer::CleanupConnections(){
    // 清理无效的输入连接
    m_incomingConnections.erase(
        std::remove_if(m_incomingConnections.begin(),
                       m_incomingConnections.end(),
                       [this](const auto& conn){
                           return conn->GetTargetNeuronIndex() >= m_neurons.size();
                       }),
        m_incomingConnections.end());
}

//---------------------------------------------------------------------
//【函数名称】 RemoveNeuron
//【函数功能】 从层中移除指定神经元，并处理所有相关连接
//【参数】 
//     - index (输入参数): 要移除的神经元索引
//     - removeIncomingCallback (输入参数): 输入连接移除回调函数
//     - removeOutgoingCallback (输入参数): 输出连接移除回调函数
//【返回值】 无
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
void Layer::RemoveNeuron(size_t index,
                          ConnectionCallback removeIncomingCallback,
                          ConnectionCallback removeOutgoingCallback){
    if (index >= m_neurons.size()){
        throw std::out_of_range("神经元索引越界");
    }

    // 1. 获取要删除的神经元及其所有连接
    auto& neuron = *m_neurons[index];

    // 2. 处理下游连接（当前神经元的输出）
    auto outgoing_conns = neuron.GetOutgoingConnections();
    for (const auto& conn : outgoing_conns){
        size_t to_layer_idx = std::get<0>(conn);
        size_t to_neuron_idx = std::get<1>(conn);
        double weight = std::get<2>(conn);

        // 使用回调通知删除连接
        if (removeOutgoingCallback){
            removeOutgoingCallback(m_layer_index, index, to_layer_idx, to_neuron_idx);
        }

        // 确保目标神经元也删除对应的输入连接
        if (m_pContext){
            try{
                Layer& tarGetLayer = m_pContext->GetLayer(to_layer_idx);
                if (to_neuron_idx < tarGetLayer.GetNeuronSize()){
                    tarGetLayer.GetNeuron(to_neuron_idx)
                        .Remove_incoming_connection(m_layer_index, index);
                }
            }
            catch (...){
                // 忽略无效层索引
            }
        }
    }

    // 3. 处理上游连接（当前神经元的输入）
    const auto& incoming_conns = neuron.Get_incoming_connections();
    for (const auto& conn : incoming_conns){
        size_t from_layer_idx = conn.first;
        size_t from_neuron_idx = conn.second;

        // 使用回调通知删除连接
        if (removeIncomingCallback){
            removeIncomingCallback(from_layer_idx, from_neuron_idx, m_layer_index, index);
        }

        // 确保源神经元也删除对应的输出连接
        if (m_pContext){
            try{
                Layer& source_layer = m_pContext->GetLayer(from_layer_idx);
                if (from_neuron_idx < source_layer.GetNeuronSize()){
                    source_layer.GetNeuron(from_neuron_idx)
                        .Remove_outgoing_connection(m_layer_index, index);
                }
            }
            catch (...){
                // 忽略无效层索引
            }
        }
    }

    // 4. 从容器中移除神经元
    m_neurons.erase(m_neurons.begin() + index);

    // 5. 更新其他神经元的连接（新增部分）
    // 5.1 更新本层其他神经元的输出连接
    for (auto& neuron_ptr : m_neurons){
        auto& neuron = *neuron_ptr;
        auto connections = neuron.GetOutgoingConnections();
        neuron.Clear_outgoing_connections();

        for (const auto& conn : connections){
            size_t to_layer = std::get<0>(conn);
            size_t to_neuron = std::get<1>(conn);
            double weight = std::get<2>(conn);

            // 跳过指向已删除神经元的连接
            if (to_layer == m_layer_index && to_neuron == index){
                continue;
            }
            // 调整指向被删除神经元之后的连接索引
            if (to_layer == m_layer_index && to_neuron > index){
                neuron.AddConnection(to_layer, to_neuron - 1, weight);
            }
            else{
                neuron.AddConnection(to_layer, to_neuron, weight);
            }
        }
    }

    // 5.2 更新其他层神经元的输出连接（指向本层的）
    if (m_pContext){
        for (size_t layer_idx = 0; layer_idx < m_pContext->GetLayerCount(); ++layer_idx){
            if (layer_idx == m_layer_index)
                continue;

            try{
                Layer& other_layer = m_pContext->GetLayer(layer_idx);
                for (size_t neuron_idx = 0; neuron_idx < other_layer.GetNeuronSize(); ++neuron_idx){
                    auto& other_neuron = other_layer.GetNeuron(neuron_idx);
                    auto connections = other_neuron.GetOutgoingConnections();
                    other_neuron.Clear_outgoing_connections();

                    for (const auto& conn : connections){
                        size_t to_layer = std::get<0>(conn);
                        size_t to_neuron = std::get<1>(conn);
                        double weight = std::get<2>(conn);

                        // 跳过指向已删除神经元的连接
                        if (to_layer == m_layer_index && to_neuron == index){
                            continue;
                        }
                        // 调整指向被删除神经元之后的连接索引
                        if (to_layer == m_layer_index && to_neuron > index){
                            other_neuron.AddConnection(to_layer, to_neuron - 1, weight);
                        }
                        else{
                            other_neuron.AddConnection(to_layer, to_neuron, weight);
                        }
                    }
                }
            }
            catch (...){
                // 忽略无效层索引
            }
        }
    }

    // 6. 清理无效的连接记录
    CleanupConnections();
}

//---------------------------------------------------------------------
//【函数名称】 SetNetworkContext
//【函数功能】 设置层的网络上下文和层索引
//【参数】 
//     - context (输入参数): 网络上下文接口指针
//     - layer_index (输入参数): 当前层在网络中的索引
//【返回值】 无
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
void Layer::SetNetworkContext(INetworkContext* context, size_t layer_index) {
    if (!context) {
        throw std::invalid_argument("Network context cannot be null");
    }
    m_pContext = context;
    m_layer_index = layer_index;
}
//---------------------------------------------------------------------
//【函数名称】 ConnectNeurons
//【函数功能】 连接当前层的神经元到目标层的指定神经元
//【参数】 
//     - from_idx (输入参数): 源神经元索引
//     - to_layer_idx (输入参数): 目标层索引
//     - to_neuron_idx (输入参数): 目标神经元索引
//     - weight (输入参数): 连接权重
//【返回值】 无
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
void Layer::ConnectNeurons(size_t from_idx, size_t to_layer_idx,
                         size_t to_neuron_idx, double weight) {
    // 基础验证
    if (!m_pContext || m_layer_index == SIZE_MAX) {
        throw std::logic_error("Network context not initialized");
    }
    
    if (from_idx >= m_neurons.size()) {
        throw std::out_of_range("Source neuron index out of range");
    }

    // 获取目标层
    Layer& targetLayer = m_pContext->GetLayer(to_layer_idx);
    if (to_neuron_idx >= targetLayer.GetNeuronSize()) {
        throw std::out_of_range("Target neuron index out of range");
    }

    // 输入层特殊处理 - 允许连接即使有外部输入
    if (m_HasExternalInput) {
        auto& src_neuron = *m_neurons[from_idx];
        
        // 1. 设置外部输入权重
        src_neuron.Set_external_input_weight(weight);
        
        // 2. 仍然需要建立连接记录
        src_neuron.AddConnection(to_layer_idx, to_neuron_idx, weight);
        
        // 3. 更新目标神经元的输入连接
        Layer& targetLayer = m_pContext->GetLayer(to_layer_idx);
        auto& target = targetLayer.GetNeuron(to_neuron_idx);
        target.Add_incoming_connection(m_layer_index, from_idx);
        
        // 4. 记录完整连接信息
        auto outgoing_conn = std::make_unique<Connection>(
            this, from_idx, &targetLayer, to_neuron_idx);
        m_outgoingConnections.push_back(std::move(outgoing_conn));
        
        return;
    }
    // 检查连接是否已存在
    auto& source = *m_neurons[from_idx];
    if (source.HasConnectionTo(to_layer_idx, to_neuron_idx)) {
        throw std::logic_error("Connection already exists");
    }

    // 建立双向连接
    try {
        auto& target = targetLayer.GetNeuron(to_neuron_idx);
        
        // 添加源到目标的连接
        source.AddConnection(to_layer_idx, to_neuron_idx, weight);
        
        // 添加目标到源的输入连接记录
        target.Add_incoming_connection(m_layer_index, from_idx);
        
        // 记录完整连接信息
        auto outgoing_conn = std::make_unique<Connection>(
            this, from_idx, &targetLayer, to_neuron_idx);
        m_outgoingConnections.push_back(std::move(outgoing_conn));
        
        auto incoming_conn = std::make_unique<Connection>(
            this, from_idx, &targetLayer, to_neuron_idx);
        targetLayer.AddIncomingConnection(std::move(incoming_conn));
        
    } catch (const std::exception& e) {
        // 回滚连接
        source.Remove_outgoing_connection(to_layer_idx, to_neuron_idx);
        targetLayer.GetNeuron(to_neuron_idx)
            .Remove_incoming_connection(m_layer_index, from_idx);
        throw;
    }
}

//---------------------------------------------------------------------
//【函数名称】 DisConnectNeurons
//【函数功能】 断开当前层神经元到目标层神经元的连接
//【参数】 
//     - from_idx (输入参数): 源神经元索引
//     - to_layer_idx (输入参数): 目标层索引
//     - to_neuron_idx (输入参数): 目标神经元索引
//【返回值】 无
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
void Layer::DisConnectNeurons(size_t from_idx, size_t to_layer_idx, size_t to_neuron_idx){
    // 类似的参数验证逻辑
    if (!m_pNetwork_ref || to_layer_idx >= m_pNetwork_ref->size()){
        throw std::runtime_error("Invalid network state");
    }

    Layer& tarGetLayer = *(*m_pNetwork_ref)[to_layer_idx];
    Neuron& source_neuron = *m_neurons[from_idx];
    Neuron& tarGetNeuron = tarGetLayer.GetNeuron(to_neuron_idx);

    // 移除连接
    source_neuron.Remove_outgoing_connection(to_layer_idx, to_neuron_idx);
    tarGetNeuron.Remove_incoming_connection(m_layer_index, from_idx);

    // 清理连接记录
    auto remove_conn = [&](auto& connections){
        connections.erase(
            std::remove_if(connections.begin(), connections.end(),
                           [=](const auto& conn){
                               return conn->GetSourceLayerIndex() == m_layer_index &&
                                      conn->GetSourceNeuronIndex() == from_idx &&
                                      conn->GetTargetLayerIndexn() == to_layer_idx &&
                                      conn->GetTargetNeuronIndex() == to_neuron_idx;
                           }),
            connections.end());
    };

    remove_conn(m_outgoingConnections);
    remove_conn(tarGetLayer.m_incomingConnections);
}

//---------------------------------------------------------------------
//【函数名称】 InsertNeuron
//【函数功能】 在指定位置插入神经元
//【参数】 
//     - position (输入参数): 要插入的位置
//     - neuron (输入参数): 要插入的神经元对象(右值引用)
//【返回值】 无
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
void Layer::InsertNeuron(size_t position, Neuron&& neuron) {
    if (position > m_neurons.size()) {
        throw std::out_of_range("Invalid neuron position");
    }

    // 输入层特殊处理
    if (m_HasExternalInput) {
        neuron.ClearDendrites();
        neuron.AddDendrite(1.0);
        neuron.SetHasExternalInput(true);
        neuron.Set_external_input_weight(1.0);
    }
    // 非输入层处理
    else if (!m_neurons.empty() && neuron.DendriteSize() != m_input_size) {
        // 自动调整树突数量以匹配层输入尺寸
        neuron.ClearDendrites();
        for (size_t i = 0; i < m_input_size; ++i) {
            neuron.AddDendrite(1.0); // 默认权重1.0
        }
    }

    // 插入神经元
    auto neuronPtr = std::make_unique<Neuron>(std::move(neuron));
    m_neurons.insert(m_neurons.begin() + position, std::move(neuronPtr));

    // 更新连接索引
    UpdateConnectionIndicesAfterInsert(position);
    
    // 更新下一层的输入尺寸
    if (m_pContext) {
        UpdateNextLayerInputSize();
    }
}

//---------------------------------------------------------------------
//【函数名称】 UpdateConnectionIndicesAfterInsert
//【函数功能】 在插入神经元后更新连接索引
//【参数】 
//     - inserted_pos (输入参数): 新神经元插入的位置
//【返回值】 无
//【开发者及日期】 李翔宇 2025.7.30
//【更改记录】 
//---------------------------------------------------------------------
void Layer::UpdateConnectionIndicesAfterInsert(size_t inserted_pos) {
    // 1. 更新本层后续神经元的输入连接索引
    for (size_t i = inserted_pos + 1; i < m_neurons.size(); ++i) {
        auto& neuron = *m_neurons[i];
        auto incoming = neuron.Get_incoming_connections();
        neuron.Clear_incoming_connections();
        for (const auto& conn : incoming) {
            size_t from_layer = conn.first;
            size_t from_neuron = conn.second;
            if (from_layer == m_layer_index && from_neuron >= inserted_pos) {
                from_neuron++; // 调整插入位置后的索引
            }
            neuron.Add_incoming_connection(from_layer, from_neuron);
        }
    }

    // 2. 更新其他层的输出连接索引
    if (m_pContext) {
        for (size_t l = 0; l < m_pContext->GetLayerCount(); ++l) {
            if (l == m_layer_index) continue;
            
            Layer& other_layer = m_pContext->GetLayer(l);
            for (size_t n = 0; n < other_layer.GetNeuronSize(); ++n) {
                auto& neuron = other_layer.GetNeuron(n);
                auto outgoing = neuron.GetOutgoingConnections();
                neuron.Clear_outgoing_connections();
                for (const auto& conn : outgoing) {
                    size_t to_layer = std::get<0>(conn);
                    size_t to_neuron = std::get<1>(conn);
                    double weight = std::get<2>(conn);
                    
                    // 特殊处理输入层连接
                    if (to_layer == m_layer_index) {
                        if (to_neuron >= inserted_pos) {
                            to_neuron++; // 调整插入位置后的索引
                        }
                        // 对于输入层，确保权重正确传递
                        if (m_HasExternalInput) {
                            m_neurons[to_neuron]->Set_external_input_weight(weight);
                        }
                    }
                    neuron.AddConnection(to_layer, to_neuron, weight);
                }
            }
        }
    }
}

//---------------------------------------------------------------------
//【函数名称】 UpdateNextLayerInputSize
//【函数功能】 更新下一层的输入尺寸
//【参数】 无
//【返回值】 无
//【开发者及日期】 李翔宇 2025.7.30
//【更改记录】 
//---------------------------------------------------------------------
void Layer::UpdateNextLayerInputSize() {
    if (!m_pContext || m_layer_index + 1 >= m_pContext->GetLayerCount()) {
        return;
    }

    Layer& next_layer = m_pContext->GetLayer(m_layer_index + 1);
    size_t new_input_size = GetNeuronSize();
    next_layer.SetInputSize(new_input_size);

    // 调整下一层神经元的树突数量
    for (size_t i = 0; i < next_layer.GetNeuronSize(); ++i) {
        auto& neuron = next_layer.GetNeuron(i);
        size_t current_dendrites = neuron.DendriteSize();
        
        if (current_dendrites < new_input_size) {
            // 补充缺失的树突
            for (size_t j = current_dendrites; j < new_input_size; ++j) {
                neuron.AddDendrite(1.0); // 默认权重
            }
        } else if (current_dendrites > new_input_size) {
            // 移除多余的树突（从后往前）
            for (size_t j = current_dendrites - 1; j >= new_input_size; --j) {
                neuron.RemoveDendrite(j);
            }
        }
    }
}

//---------------------------------------------------------------------
//【函数名称】 GetLayerSafe
//【函数功能】 安全获取网络中指定索引处的层指针（带边界检查）
//【参数】 index [输入] - 要获取的层的索引值（从0开始）
//【返回值】 Layer* - 成功返回对应层的裸指针，失败返回nullptr
//                （当网络不存在或索引越界时返回nullptr）
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
Layer* Layer::GetLayerSafe(size_t index)
{
    if (!m_pNetwork_ref || index >= m_pNetwork_ref->size())
        return nullptr;
    return (*m_pNetwork_ref)[index].get();
}

//---------------------------------------------------------------------
//【函数名称】 SetHasExternalInput
//【函数功能】 设置当前层是否具有外部输入的标志位
//【参数】 has_input [输入] - 布尔值，true表示有外部输入，false表示无
//【返回值】 无
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
void Layer::SetHasExternalInput(bool has_input) { 
    m_HasExternalInput = has_input; 
}

//---------------------------------------------------------------------
//【函数名称】 HasExternalInput
//【函数功能】 获取当前层是否具有外部输入的标志位状态
//【参数】 无
//【返回值】 bool - true表示有外部输入，false表示无
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
bool Layer::HasExternalInput() const { 
    return m_HasExternalInput; 
}

//---------------------------------------------------------------------
//【函数名称】 GetInputSize
//【函数功能】 获取当前层的输入尺寸
//【参数】 无
//【返回值】 size_t - 当前层的输入尺寸值
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
size_t Layer::GetInputSize() const { 
    return m_input_size; 
}

//---------------------------------------------------------------------
//【函数名称】 SetInputSize
//【函数功能】 设置当前层的输入尺寸
//【参数】 size [输入] - 要设置的输入尺寸值
//【返回值】 无
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
void Layer::SetInputSize(size_t size) { 
    m_input_size = size; 
}
