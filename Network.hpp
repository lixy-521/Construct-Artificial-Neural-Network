//---------------------------------------------------------------------
//【文件名】 Network.hpp
//【功能模块和目的】 实现神经网络类，管理网络结构和执行前向传播
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//      2025.7.25 李翔宇 添加网络结构管理接口
//      2025.7.26 李翔宇 增加网络验证功能
//      2025.7.30 修改为继承自AnnBaseClass
//---------------------------------------------------------------------

#ifndef NETWORK_H
#define NETWORK_H

#include "AnnPreDeclare.hpp"
#include "AnnBaseClass.hpp"
#include "Layer.hpp"
#include "INetworkContext.hpp"

#include <vector>
#include <string>
#include <stdexcept>
#include <algorithm>

//-----------------------------------------------------------------------------
// 【类名】Network
// 【功能】神经网络实现类，管理网络结构和执行前向传播
// 【接口说明】
//      1. 网络结构管理接口：
//          - AddLayer()：添加网络层
//          - RemoveLayer()：删除网络层
//          - InsertLayer()：插入网络层
//      2. 计算接口：
//          - Forward()：执行前向传播计算
//      3. 验证接口：
//          - ValidateConnections()：检查循环连接
//          - CheckNeuronStates()：验证神经元连接状态
//      4. 访问接口：
//          - GetLayer()：获取指定网络层
//          - GetLayers()：获取所有网络层
//      5. 继承接口：
//          - INetworkContext定义的所有纯虚函数
// 【开发者及日期】李翔宇 2025.7.25
// 【更改记录】
//-----------------------------------------------------------------------------
class Network: public AnnBaseClass, public INetworkContext {
public:
    // 构造函数
    explicit Network(const std::string& network_id = "");
    // 禁止拷贝构造
    Network(const Network&) = delete;
    // 禁止拷贝赋值
    Network& operator=(const Network&) = delete;
    // 默认移动构造
    Network(Network&&) = default;
    // 默认移动赋值
    Network& operator=(Network&&) = default;
    // 克隆
    Network* Clone() const override;
    // 获取输出
    const std::vector<double>& GetOutputs() const;

    // 添加网络层（移动语义）
    void AddLayer(std::unique_ptr<Layer> layer);
    // 获取网络层数量
    size_t GetLayerSize() const noexcept;
    // 获取网络标识符
    const std::string& GetID() const noexcept;
    // 执行前向传播计算（覆盖AnnBaseClass的Forward）
    void Forward(const std::vector<double>& inputs);
    // 下标运算符重载（非常量版本）
    Layer& operator[](size_t index);
    // 下标运算符重载（常量版本）
    const Layer& operator[](size_t index) const;
    // 删除指定索引的网络层
    void RemoveLayer(size_t index);
    // 获取所有网络层的常量引用
    const std::vector<std::unique_ptr<Layer>>& GetLayers() const;
    // 清空网络所有层
    void Clear() noexcept;

    // 设置网络标识符
    // 参数：new_id - 新标识符
    void SetID(const std::string& new_id);
    // 获取父网络指针（用于嵌套网络）
    Network* GetParentNetwork();

    // 实现INetworkContext接口方法
    // 获取网络层数量
    size_t GetLayerCount() const noexcept override;
    // 获取指定索引的层（常量版本）
    const Layer& GetLayer(size_t index) const override;
    // 获取指定索引的层（非常量版本）
    Layer& GetLayer(size_t index) override;
    // 获取当前处理的层索引
    virtual size_t GetCurrentLayerIndex() const noexcept override;
    // 验证网络结构有效性
    bool IsValid() const;
    // 检查网络是否存在循环连接
    bool HasCycles() const;
    // 检查所有神经元是否已连接
    bool IsAllNeuronsConnected() const;
    // 在指定位置插入网络层
    void InsertLayer(size_t position, std::unique_ptr<Layer> layer);

protected:
    // 实现AnnBaseClass纯虚函数
    // 检查输入数据size是否满足要求
    bool IsValidInputs(const std::vector<double>& Inputs) const override;
    // 将输入转换为自身输出的变换
    std::vector<double> Transform() const override;
    // 当前处理的层索引（用于网络构建过程）
    size_t m_current_layer_index = 0;

private:
    // 网络层集合，使用智能指针管理
    std::vector<std::unique_ptr<Layer>> m_layers;
    // 网络标识符
    std::string m_id;
    // 深度优先搜索检查循环连接
    bool HasCyclesDfs(size_t layer_idx, size_t neuron_idx, 
                       std::vector<bool>& visited, 
                       std::vector<bool>& recursion_stack) const;
};

#endif // NETWORK_H