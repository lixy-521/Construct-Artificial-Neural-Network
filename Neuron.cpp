//---------------------------------------------------------------------
//【文件名】 Neuron.cpp
//【功能模块和目的】 实现神经元类 
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------


#include "Neuron.hpp"
#include "SumFunction.hpp"
#include "Soma.hpp"

#include <algorithm>
#include <functional>
#include <iostream>

template <typename Base, typename Derived>

//---------------------------------------------------------------------
//【函数名称】 unique_ptr_cast
//【函数功能】 智能指针类型安全转换模板函数
//【模板参数】
//     - Base: 目标基类类型
//     - Derived: 派生类类型
//【参数】
//     - ptr (输入参数): 待转换的unique_ptr右值引用
//【返回值】 std::unique_ptr<Base>: 转换后的基类智能指针
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------
std::unique_ptr<Base> unique_ptr_cast(std::unique_ptr<Derived>&& ptr){
    static_assert(std::is_base_of<Base, Derived>::value,
                  "Derived must be derived from Base");
    return std::unique_ptr<Base>(ptr.release());
}

//---------------------------------------------------------------------
//【函数名称】 Clone
//【函数功能】 实现神经元的深拷贝克隆
//【返回值】 AnnBaseClass*: 指向新神经元对象的基类指针
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------
AnnBaseClass* Neuron::Clone() const{
    return new Neuron(*this);
}

//---------------------------------------------------------------------
//【函数名称】 IsValidInputs
//【函数功能】 验证输入向量尺寸是否匹配树突数量
//【参数】
//     - Inputs (输入参数): 待验证的输入向量
//【返回值】 bool: 输入是否有效
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------
bool Neuron::IsValidInputs(const std::vector<double>& Inputs) const {
    return Inputs.size() == m_dendrites.size();
}

//---------------------------------------------------------------------
//【函数名称】 Transform
//【函数功能】 将神经元输出转换为标准向量格式
//【返回值】 std::vector<double>: 包含单个输出值的向量
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------
std::vector<double> Neuron::Transform() const {
    std::vector<double> output;
    output.push_back(Calculate());
    return output;
}

//---------------------------------------------------------------------
//【函数名称】 Calculate
//【函数功能】 基于基类存储的输入计算神经元输出
//【返回值】 double: 神经元激活输出值
//【异常】
//     - 当输入尺寸不匹配时抛出runtime_error
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------
double Neuron::Calculate() const {
    if (!IsValidInputs(Inputs)) {
        throw std::runtime_error("Input size mismatch");
    }

    double weighted_sum = 0.0;
    for (size_t i = 0; i < Inputs.size(); ++i) {
        weighted_sum += Inputs[i] * m_dendrites[i].GetWeight();
    }

    return m_pActivationFunc->Calculate(weighted_sum + m_soma.GetBias());
}

//---------------------------------------------------------------------
//【函数名称】 Neuron (拷贝构造函数)
//【函数功能】 实现神经元的深拷贝构造
//【参数】
//     - other (输入参数): 源神经元对象
//【异常】
//     - 当激活函数克隆失败时抛出runtime_error
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
Neuron::Neuron(const Neuron& other)
    : AnnBaseClass(other),  // 调用基类拷贝构造函数
      m_dendrites(other.m_dendrites),
      m_axon(other.m_axon),
      m_soma(other.m_soma),
      m_id(other.m_id + "_copy"),  // 添加_copy后缀以示区别
      m_incoming_connections(other.m_incoming_connections),
      m_outgoing_connections(other.m_outgoing_connections),
      m_HasExternalInput(other.m_HasExternalInput),
      m_rExternalInputWeight(other.m_rExternalInputWeight),
      m_NeuronIndex(other.m_NeuronIndex){
    // 深拷贝激活函数
    if (other.m_pActivationFunc)
    {
        auto cloned = other.m_pActivationFunc->Clone();
        m_pActivationFunc.reset(dynamic_cast<ActivationFunction *>(cloned));
        if (!m_pActivationFunc)
        {
            delete cloned; // 避免内存泄漏
            throw std::runtime_error("Failed to clone activation function");
        }
    }
}

//---------------------------------------------------------------------
//【函数名称】 Neuron (构造函数)
//【函数功能】 创建神经元对象并初始化ID、默认参数和激活函数
//【参数】 
//     - neuron_id (输入参数): 神经元标识符(可选)
//【返回值】 无
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
Neuron::Neuron(const std::string& neuron_id)
    : m_id(neuron_id.empty() ? "neuron_" + std::to_string(reinterpret_cast<uintptr_t>(this)) : neuron_id),
      m_axon(1.0),
      m_soma(
          std::make_unique<WeightedSum>(),
          std::make_unique<LinearActivation>()),  // 直接使用外部实现
      m_pActivationFunc(std::make_unique<LinearActivation>()){
    //空
}

//---------------------------------------------------------------------
//【函数名称】 Neuron (移动构造函数)
//【函数功能】 通过移动语义从另一个神经元构造新神经元
//【参数】 
//     - other (输入参数): 源神经元对象(右值引用)
//【返回值】 无
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
Neuron::Neuron(Neuron&& other) noexcept
    : m_dendrites(std::move(other.m_dendrites)),
      m_axon(std::move(other.m_axon)),
      m_soma(std::move(other.m_soma)),
      m_id(std::move(other.m_id)),
      m_pActivationFunc(std::move(other.m_pActivationFunc)) // 直接移动
{
    other.m_pActivationFunc.reset();
}

//---------------------------------------------------------------------
//【函数名称】 operator= (移动赋值运算符)
//【函数功能】 通过移动语义从另一个神经元赋值
//【参数】 
//     - other (输入参数): 源神经元对象(右值引用)
//【返回值】 Neuron&: 当前神经元引用
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
Neuron& Neuron::operator=(Neuron&& other) noexcept
{
    if (this != &other)
    {
        m_dendrites = std::move(other.m_dendrites);
        m_axon = std::move(other.m_axon);
        m_soma = std::move(other.m_soma);
        m_id = std::move(other.m_id);
        m_pActivationFunc = std::move(other.m_pActivationFunc);
        other.m_pActivationFunc.reset();
    }
    return *this;
}

//---------------------------------------------------------------------
//【函数名称】 HasConnectionTo
//【函数功能】 检查是否存在到指定神经元的连接
//【参数】 
//     - layer_idx (输入参数): 目标层索引
//     - neuron_idx (输入参数): 目标神经元索引
//【返回值】 bool: 是否存在连接
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
bool Neuron::HasConnectionTo(size_t layer_idx, size_t neuron_idx) const {
    for (const auto& conn : m_outgoing_connections) {
        if (std::get<0>(conn) == layer_idx && 
            std::get<1>(conn) == neuron_idx) {
            return true;
        }
    }
    return false;
}

//---------------------------------------------------------------------
//【函数名称】 GetConnectionWeight
//【函数功能】 获取到指定神经元的连接权重
//【参数】 
//     - layer_idx (输入参数): 目标层索引
//     - neuron_idx (输入参数): 目标神经元索引
//【返回值】 double: 连接权重
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
double Neuron::GetConnectionWeight(size_t layer_idx, size_t neuron_idx) const {
    for (const auto& conn : m_outgoing_connections) {
        if (std::get<0>(conn) == layer_idx && 
            std::get<1>(conn) == neuron_idx) {
            return std::get<2>(conn);
        }
    }
    throw std::runtime_error("Connection not found");
}

//---------------------------------------------------------------------
//【函数名称】 Process
//【函数功能】 处理输入信号(计算加权和并激活)
//【参数】 无
//【返回值】 无
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
void Neuron::Process(){
    Forward(Inputs);
}

//---------------------------------------------------------------------
//【函数名称】 AddDendrite
//【函数功能】 添加一个树突(输入连接)
//【参数】 
//     - initial_weight (输入参数): 初始权重值
//【返回值】 无
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
void Neuron::AddDendrite(double initial_weight){
    m_dendrites.emplace_back(initial_weight);
}

//---------------------------------------------------------------------
//【函数名称】 RemoveDendrite
//【函数功能】 移除指定索引的树突
//【参数】 
//     - index (输入参数): 树突索引
//【返回值】 无
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
void Neuron::RemoveDendrite(size_t index){
    Validate_dendrite_index(index);
    m_dendrites.erase(m_dendrites.begin() + index);
}

//---------------------------------------------------------------------
//【函数名称】 ClearDendrites
//【函数功能】 清除所有树突连接
//【参数】 无
//【返回值】 无
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
void Neuron::ClearDendrites(){
    m_dendrites.clear();
}

//---------------------------------------------------------------------
//【函数名称】 DendriteSize
//【函数功能】 获取树突(输入连接)数量
//【参数】 无
//【返回值】 size_t: 树突数量
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
size_t Neuron::DendriteSize() const noexcept{
    return m_dendrites.size();
}

//---------------------------------------------------------------------
//【函数名称】 GetActiveConnectionCount
//【函数功能】 获取活跃连接数量
//【参数】 无
//【返回值】 size_t: 活跃连接数
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
size_t Neuron::GetActiveConnectionCount() const {
    return m_outgoing_connections.size();
}

//---------------------------------------------------------------------
//【函数名称】 Incoming_GetConnectionCount
//【函数功能】 获取输入连接数量
//【参数】 无
//【返回值】 size_t: 输入连接数
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
size_t Neuron::Incoming_GetConnectionCount() const noexcept {
    return m_incoming_connections.size();
}

//---------------------------------------------------------------------
//【函数名称】 Outgoing_GetConnectionCount
//【函数功能】 获取输出连接数量
//【参数】 无
//【返回值】 size_t: 输出连接数
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
size_t Neuron::Outgoing_GetConnectionCount() const noexcept {
    return m_outgoing_connections.size();
}

//---------------------------------------------------------------------
//【函数名称】 Total_GetConnectionCount
//【函数功能】 获取总连接数量(输入+输出)
//【参数】 无
//【返回值】 size_t: 总连接数
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
size_t Neuron::Total_GetConnectionCount() const noexcept {
    return Incoming_GetConnectionCount() + Outgoing_GetConnectionCount();
}

//---------------------------------------------------------------------
//【函数名称】 Add_incoming_connection
//【函数功能】 添加输入连接记录
//【参数】 
//     - from_layer_idx (输入参数): 源层索引
//     - from_neuron_idx (输入参数): 源神经元索引
//【返回值】 无
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
void Neuron::Add_incoming_connection(size_t from_layer_idx, size_t from_neuron_idx) {
        m_incoming_connections.emplace_back(from_layer_idx, from_neuron_idx);
    }

//---------------------------------------------------------------------
//【函数名称】 SetDendriteWeight
//【函数功能】 设置指定树突的权重
//【参数】 
//     - index (输入参数): 树突索引
//     - weight (输入参数): 权重值
//【返回值】 无
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------    
void Neuron::SetDendriteWeight(size_t index, double weight){
    Validate_dendrite_index(index);
    m_dendrites[index].SetWeight(weight);
}

//---------------------------------------------------------------------
//【函数名称】 SetSoma
//【函数功能】 设置神经元胞体的求和函数和激活函数
//【参数】 
//     - sum_func (输入参数): 求和函数指针
//     - activation_func (输入参数): 激活函数指针
//【返回值】 无
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
void Neuron::SetSoma(std::unique_ptr<SumFunction> sum_func,
                      std::unique_ptr<ActivationFunction> activation_func){
    m_soma.SetSumFunction(std::move(sum_func));
    m_soma.SetActivationFunction(std::move(activation_func));
}

//---------------------------------------------------------------------
//【函数名称】 SetSomaBias
//【函数功能】 设置神经元偏置值
//【参数】 
//     - bias (输入参数): 偏置值
//【返回值】 无
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
void Neuron::SetSomaBias(double bias){
    m_soma.SetBias(bias);
}

//---------------------------------------------------------------------
//【函数名称】 SetAxonWeight
//【函数功能】 设置轴突(输出)权重
//【参数】 
//     - weight (输入参数): 权重值
//【返回值】 无
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
void Neuron::SetAxonWeight(double weight){
    m_axon.SetWeight(weight);
}

//---------------------------------------------------------------------
//【函数名称】 empty
//【函数功能】 检查神经元是否没有树突连接
//【参数】 无
//【返回值】 bool: 是否为空
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
bool Neuron::IsEmpty() const noexcept{
    return m_dendrites.empty();
}

//---------------------------------------------------------------------
//【函数名称】 GetID
//【函数功能】 获取神经元ID
//【参数】 无
//【返回值】 const std::string&: 神经元ID
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
const std::string& Neuron::GetID() const noexcept{
    return m_id;
}

//---------------------------------------------------------------------
//【函数名称】 begin
//【函数功能】 获取树突迭代器起始位置
//【参数】 无
//【返回值】 iterator: 树突迭代器起始位置
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
Neuron::iterator Neuron::begin(){
    return iterator(m_dendrites.data());
}

//---------------------------------------------------------------------
//【函数名称】 end
//【函数功能】 获取树突迭代器结束位置
//【参数】 无
//【返回值】 iterator: 树突迭代器结束位置
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
Neuron::iterator Neuron::end(){
    return iterator(m_dendrites.data() + m_dendrites.size());
}

//---------------------------------------------------------------------
//【函数名称】 get_dendrites
//【函数功能】 获取所有树突的常量引用
//【参数】 无
//【返回值】 const std::vector<Synapse>&: 树突集合
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
const std::vector<Synapse>& Neuron::GetDendrites() const noexcept{
    return m_dendrites;
}

//---------------------------------------------------------------------
//【函数名称】 get_axon
//【函数功能】 获取轴突的常量引用
//【参数】 无
//【返回值】 const Synapse&: 轴突引用
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
const Synapse& Neuron::GetAxon() const noexcept{
    return m_axon;
}

//---------------------------------------------------------------------
//【函数名称】 get_soma
//【函数功能】 获取胞体的常量引用
//【参数】 无
//【返回值】 const Soma&: 胞体引用
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
const Soma& Neuron::GetSoma() const noexcept{
    return m_soma;
}

//---------------------------------------------------------------------
//【函数名称】 validate_dendrite_index
//【函数功能】 验证树突索引是否有效
//【参数】 
//     - index (输入参数): 树突索引
//【返回值】 无
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
void Neuron::Validate_dendrite_index(size_t index) const{
    if (index >= m_dendrites.size()){
        throw std::out_of_range("Dendrite index out of range");
    }
}

//---------------------------------------------------------------------
//【函数名称】 prepare_computation
//【函数功能】 准备计算前验证输入大小是否匹配
//【参数】 
//     - inputs (输入参数): 输入向量
//【返回值】 无
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
void Neuron::Prepare_computation(const std::vector<double>& inputs) const{
    if (inputs.size() != m_dendrites.size()){
        throw std::runtime_error("Input size " + std::to_string(inputs.size()) +
                                 " doesn't match dendrite count " +
                                 std::to_string(m_dendrites.size()));
    }
}

//---------------------------------------------------------------------
//【函数名称】 GetWeights
//【函数功能】 获取所有树突的权重值
//【参数】 无
//【返回值】 std::vector<double>: 权重值集合
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
std::vector<double> Neuron::GetWeights() const{
    std::vector<double> weights;
    for (const auto& dendrite : m_dendrites){
        weights.push_back(dendrite.GetWeight());
    }
    return weights;
}

//---------------------------------------------------------------------
//【函数名称】 SetBias
//【函数功能】 设置神经元偏置值
//【参数】 
//     - bias (输入参数): 偏置值
//【返回值】 无
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
void Neuron::SetBias(double bias){
    m_soma.SetBias(bias); // 通过Soma对象设置偏置
}

//---------------------------------------------------------------------
//【函数名称】 SetID
//【函数功能】 设置神经元ID
//【参数】 
//     - id (输入参数): 新ID
//【返回值】 无
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
void Neuron::SetID(const std::string& id){
    if (id.empty()){
        throw std::invalid_argument("Neuron ID cannot be empty");
    }
    m_id = id;
}

//---------------------------------------------------------------------
//【函数名称】 SetActivationFunction
//【函数功能】 设置激活函数
//【参数】 
//     - func (输入参数): 激活函数指针
//【返回值】 无
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
void Neuron::SetActivationFunction(ActivationFunctionPtr func) {
    if (!func) {
        std::cerr << "Error: Null activation function provided!" << std::endl;
        return;
    }
    m_pActivationFunc = std::move(func);
    
    // 安全转换克隆结果
    auto baseClone = m_pActivationFunc->Clone(); // 获取基类指针
    ActivationFunction* derived = dynamic_cast<ActivationFunction*>(baseClone);
    if (!derived) {
        delete baseClone; // 避免内存泄漏
        throw std::runtime_error("Type conversion failed in activation function cloning");
    }
    m_soma.SetActivationFunction(ActivationFunctionPtr(derived));
}

//---------------------------------------------------------------------
//【函数名称】 GetActivationFunction
//【函数功能】 获取当前激活函数的常量引用
//【参数】 无
//【返回值】 const ActivationFunction&: 激活函数引用
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
const ActivationFunction& Neuron::GetActivationFunction() const{
    // 直接返回神经元自己的激活函数，而不是Soma中的适配器
    return *m_pActivationFunc;
}

//---------------------------------------------------------------------
//【函数名称】 AddConnection
//【函数功能】 添加输出连接记录
//【参数】 
//     - to_layer_idx (输入参数): 目标层索引
//     - to_neuron_idx (输入参数): 目标神经元索引
//     - weight (输入参数): 连接权重
//【返回值】 无
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
void Neuron::AddConnection(size_t to_layer_idx, size_t to_neuron_idx, double weight){
    m_outgoing_connections.emplace_back(to_layer_idx, to_neuron_idx, weight);
}



//---------------------------------------------------------------------
//【函数名称】 GetOutgoingConnections
//【函数功能】 获取所有输出连接的常量引用
//【参数】 无
//【返回值】 const std::vector<std::tuple<size_t, size_t, double>>&: 输出连接集合
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
const std::vector<std::tuple<size_t, size_t, double>>& Neuron::GetOutgoingConnections() const noexcept{
    return m_outgoing_connections;
}

//---------------------------------------------------------------------
//【函数名称】 GetBias
//【函数功能】 获取当前偏置值
//【参数】 无
//【返回值】 double: 偏置值
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
double Neuron::GetBias() const noexcept{
    return m_soma.GetBias(); // 假设Soma类有GetBias()方法
}

//---------------------------------------------------------------------
//【函数名称】 Remove_incoming_connection
//【函数功能】 移除指定输入连接记录
//【参数】 
//     - from_layer_idx (输入参数): 源层索引
//     - from_neuron_idx (输入参数): 源神经元索引
//【返回值】 无
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
void Neuron::Remove_incoming_connection(size_t from_layer_idx, size_t from_neuron_idx){
    m_incoming_connections.erase(
        std::remove_if(m_incoming_connections.begin(),
                       m_incoming_connections.end(),
                       [from_layer_idx, from_neuron_idx](const auto& conn)
                       {
                           return conn.first == from_layer_idx &&
                                  conn.second == from_neuron_idx;
                       }),
        m_incoming_connections.end());
}

//---------------------------------------------------------------------
//【函数名称】 remove_outgoing_connection
//【函数功能】 移除指定输出连接记录
//【参数】 
//     - to_layer_idx (输入参数): 目标层索引
//     - to_neuron_idx (输入参数): 目标神经元索引
//【返回值】 无
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
void Neuron::Remove_outgoing_connection(size_t to_layer_idx, size_t to_neuron_idx){
    m_outgoing_connections.erase(
        std::remove_if(m_outgoing_connections.begin(),
                       m_outgoing_connections.end(),
                       [to_layer_idx, to_neuron_idx](const auto& conn)
                       {
                           return std::get<0>(conn) == to_layer_idx &&
                                  std::get<1>(conn) == to_neuron_idx;
                       }),
        m_outgoing_connections.end());
}

//---------------------------------------------------------------------
//【函数名称】 Clear_incoming_connections
//【函数功能】 清除所有输入连接记录
//【参数】 无
//【返回值】 无
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
void Neuron::Clear_incoming_connections(){
    m_incoming_connections.clear();
}

//---------------------------------------------------------------------
//【函数名称】 Clear_outgoing_connections
//【函数功能】 清除所有输出连接记录
//【参数】 无
//【返回值】 无
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
void Neuron::Clear_outgoing_connections(){
    m_outgoing_connections.clear();
}

//---------------------------------------------------------------------
//【函数名称】 Get_incoming_connections
//【函数功能】 获取所有输入连接的常量引用
//【参数】 无
//【返回值】 const std::vector<std::pair<size_t, size_t>>&: 输入连接集合
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
const std::vector<std::pair<size_t, size_t>>& Neuron::Get_incoming_connections() const noexcept{
    return m_incoming_connections;
}

//---------------------------------------------------------------------
//【函数名称】 calculate
//【函数功能】 计算神经元输出(加权和+激活函数)
//【参数】 
//     - inputs (输入参数): 输入向量
//【返回值】 double: 神经元输出值
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
double Neuron::Calculate(const std::vector<double>& inputs) const {

    // 对于普通神经元，检查输入大小是否匹配dendrite数量
    if (inputs.size() != m_dendrites.size()) {
        std::cerr << "Error in neuron " << m_id << ": "
                  << "Expected " << m_dendrites.size() << " inputs, "
                  << "got " << inputs.size() << std::endl;
        throw std::runtime_error("Input size mismatch");
    }

    // 计算加权和
    double weighted_sum = 0.0;
    for (size_t i = 0; i < inputs.size(); ++i) {
        weighted_sum += inputs[i] * m_dendrites[i].GetWeight();
    }

    // 计算激活函数输出
    double output = m_pActivationFunc->Calculate(weighted_sum + m_soma.GetBias());
    return output;
}

//---------------------------------------------------------------------
//【函数名称】 SetHasExternalInput
//【函数功能】 设置是否有外部输入标志
//【参数】 
//     - has (输入参数): 是否有外部输入
//【返回值】 无
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
void Neuron::SetHasExternalInput(bool has) { 
    m_HasExternalInput = has; 
} 

//---------------------------------------------------------------------
//【函数名称】 HasExternalInput
//【函数功能】 检查是否有外部输入
//【参数】 无
//【返回值】 bool: 是否有外部输入
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
bool Neuron::HasExternalInput() const { 
    return m_HasExternalInput; 
}

//---------------------------------------------------------------------
//【函数名称】 Set_external_input_weight
//【函数功能】 设置外部输入权重
//【参数】 
//     - weight (输入参数): 权重值
//【返回值】 无
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
void Neuron::Set_external_input_weight(double weight) { 
    m_rExternalInputWeight = weight; 
}

//---------------------------------------------------------------------
//【函数名称】 Get_external_input_weight
//【函数功能】 获取外部输入权重
//【参数】 无
//【返回值】 double: 外部输入权重
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
double Neuron::Get_external_input_weight() const { 
    return m_rExternalInputWeight; 
}

//---------------------------------------------------------------------
//【函数名称】 Calculate_with_external_input
//【函数功能】 计算带外部输入的神经元输出
//【参数】 
//     - weighted_input (输入参数): 加权输入值
//【返回值】 double: 神经元输出值
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
double Neuron::Calculate_with_external_input(double weighted_input) {
    return m_pActivationFunc->Calculate(weighted_input + m_soma.GetBias());
}
