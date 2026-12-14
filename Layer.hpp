//---------------------------------------------------------------------
//【文件名】 Layer.hpp
//【功能模块和目的】 实现神经网络层类
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
// 2023.11.1 修改为继承自AnnBaseClass
//---------------------------------------------------------------------

#ifndef LAYER_H
#define LAYER_H

#include "AnnPreDeclare.hpp"
#include "AnnBaseClass.hpp"
#include "Neuron.hpp"
#include "Connection.hpp"
#include "INetworkContext.hpp"

#include <vector>
#include <memory>
#include <functional>
#include <algorithm>

//-----------------------------------------------------------------------------
// 【类名】Layer
// 【功能】神经网络层实现，管理神经元集合和层间连接
// 【接口说明】
//      1. 神经元管理接口：
//          - AddNeuron()：添加神经元
//          - RemoveNeuron()：删除神经元
//          - ConfigureNeuron()：配置神经元参数
//      2. 计算接口：
//          - ForwardPropagation()：执行前向传播计算
//      3. 连接管理接口：
//          - ConnectLayers()：建立层间连接
//          - DisconnectLayers()：断开层间连接
//      4. 上下文接口：
//          - SetContext()：设置网络上下文
//          - GetContext()：获取网络上下文
// 【开发者及日期】李翔宇 2025.7.25
// 【更改记录】
// 2023.11.1 修改为继承自AnnBaseClass
//-----------------------------------------------------------------------------
class Layer : public AnnBaseClass {
public:
    // 构造函数
    explicit Layer(const std::string& layer_id = "", 
                  size_t neuron_count = 0, 
                  size_t input_size = 0);
    // 禁止拷贝
    Layer(const Layer&) = delete;
    // 禁止拷贝赋值
    Layer& operator=(const Layer&) = delete;
    // 移动语义
    Layer(Layer&&) = default;
    // 移动赋值
    Layer& operator=(Layer&&) = default;
    // 执行神经网络层的前向传播计算
    std::vector<double> Forward(const std::vector<double>& inputs);
    
    // 实现AnnBaseClass纯虚函数
    bool IsValidInputs(const std::vector<double>& inputs) const override;
    // 执行层的变换计算
    std::vector<double> Transform() const override;
    // 克隆
    AnnBaseClass* Clone() const override { return nullptr; } // Layer不可拷贝，返回nullptr
    
    // 批量添加神经元
    void AddNeurons(size_t count, size_t input_size);
    // 获取神经元数量
    size_t GetNeuronSize() const noexcept;
    // 获取层ID
    const std::string& GetID() const noexcept;
    // 批量配置神经元
    void ConfigureNeurons(std::function<void(Neuron&)> config_func);
    // 获取神经元引用
    Neuron& operator[](size_t index);
    // 获取神经元常量引用
    const Neuron& operator[](size_t index) const;
    // 获取神经元数量
    const std::vector<std::unique_ptr<Neuron>>& GetNeurons() const noexcept;
    // 添加神经元
    void AddNeuron(size_t input_size);
    // 添加神经元（移动语义）
    void AddNeuron(Neuron&& neuron);
    // 获取神经元索引
    Neuron& GetNeuron(size_t index);
    // 获取神经元常量引用
    const Neuron& GetNeuron(size_t index) const;
    // 删除神经元前向连接
    void RemoveOutgoingConnectionsTo(Layer* targetLayer);
    // 删除神经元后向连接
    void RemoveIncomingConnectionsFrom(Layer* sourceLayer);
    // 添加后向连接
    void AddOutgoingConnection(std::unique_ptr<Connection> conn);
    // 添加前向连接
    void AddIncomingConnection(std::unique_ptr<Connection> conn);
    // 获取层索引
    void SetLayerIndex(size_t index);
    // 获取层索引
    size_t GetLayerIndex() const;
    // 修改连接相关方法，使用回调函数
    using ConnectionCallback = std::function<void(size_t from_layer_idx, size_t from_neuron_idx, 
                                                size_t to_layer_idx, size_t to_neuron_idx)>;
    // 删除神经元
    void RemoveNeuron(size_t index, ConnectionCallback removeIncomingCallback, 
                      ConnectionCallback removeOutgoingCallback);
    // 更新连接索引
    void UpdateConnectionIndices(size_t removed_index);
    // 清理无效连接
    void CleanupConnections();
    // 设置网络上下文（替代直接依赖Network）
    void SetNetworkContext(INetworkContext* context, size_t layer_index);
    // 连接神经元（通过接口访问其他层）
    void ConnectNeurons(size_t from_idx, size_t to_layer_idx, 
                        size_t to_neuron_idx, double weight);
    // 获取神经元安全信息
    Layer* GetLayerSafe(size_t index);
    // 断开两个神经元之间的连接
    void DisConnectNeurons(size_t from_idx, size_t to_layer_idx, size_t to_neuron_idx);
    // 设置本层是否具有外部输入
    void SetHasExternalInput(bool has_input);
    // 检查本层是否具有外部输入
    bool HasExternalInput() const;
    // 获取本层的输入尺寸
    size_t GetInputSize() const;
    // 设置本层的输入尺寸
    void SetInputSize(size_t size);
    // 在指定位置插入神经元
    void InsertNeuron(size_t position, Neuron&& neuron);
    // 在插入神经元后更新连接索引
    void UpdateConnectionIndicesAfterInsert(size_t inserted_position);
    // 更新下一层的输入尺寸
    void UpdateNextLayerInputSize();


private:
    // 神经元集合，使用智能指针管理
    std::vector<std::unique_ptr<Neuron>> m_neurons;
    // 层标识符
    std::string m_id;
    // 输入向量维度
    size_t m_input_size;
    // 当前层在网络中的索引
    size_t m_layer_index = SIZE_MAX;
    // 输出连接集合（指向下一层）
    std::vector<std::unique_ptr<Connection>> m_outgoingConnections;
    // 输入连接集合（来自上一层）
    std::vector<std::unique_ptr<Connection>> m_incomingConnections;
    // 指向所属网络的层集合的指针（通过上下文间接访问）
    std::vector<std::unique_ptr<Layer>>* m_pNetwork_ref = nullptr;  
    // 网络上下文接口
    INetworkContext* m_pContext = nullptr;
    // 标记是否接收外部输入（如输入层）
    bool m_HasExternalInput = false;
};

#endif // LAYER_H