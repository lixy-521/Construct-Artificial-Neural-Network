//---------------------------------------------------------------------
//【文件名】 Neuron.hpp
//【功能模块和目的】 实现神经元类
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------

#ifndef NEURON_H
#define NEURON_H

#include "AnnPreDeclare.hpp"
#include "AnnBaseClass.hpp"
#include "Synapse.hpp"
#include "Soma.hpp"

#include <vector>
#include <string>
#include <memory>
#include <stdexcept>
#include <functional>

//------------------------------------------------------------------------------
// 【类名】Neuron
// 【功能】表示神经网络中的单个神经元，负责接收输入、处理信号并产生输出
// 【接口说明】
//    构造/析构：
//      - 构造函数可指定神经元ID
//      - 禁止拷贝构造/赋值，支持移动语义
//    核心功能：
//      - Process(): 处理输入信号并产生输出
//      - Calculate(): 计算给定输入的输出值
//    连接管理：
//      - 添加/删除/查询输入/输出连接
//      - 获取连接信息
//    配置接口：
//      - 设置/获取偏置值
//      - 设置/获取激活函数
//      - 设置/获取突触权重
//    状态查询：
//      - 获取神经元ID
//      - 获取连接数量
//      - 检查是否为空
// 【成员变量】
//    m_dendrites: 输入突触集合
//    m_axon: 输出突触
//    m_soma: 细胞体，包含求和函数和激活函数
//    m_id: 神经元唯一标识
//    m_incoming_connections: 输入连接信息
//    m_outgoing_connections: 输出连接信息
//    m_HasExternalInput: 是否有外部输入标志
//    m_rExternalInputWeight: 外部输入权重
//    m_NeuronIndex: 在层中的索引位置
//    m_pActivationFunc: 激活函数对象
// 【开发者及日期】 李翔宇 2025.7.25
// 【更改记录】
//------------------------------------------------------------------------------
class Neuron : public AnnBaseClass {
public:

    using ActivationFunction = ::ActivationFunction;  // 使用全局定义
    using ActivationFunctionPtr = std::unique_ptr<ActivationFunction>;

    // 实现 AnnBaseClass 的纯虚函数
    bool IsValidInputs(const std::vector<double>& Inputs) const override;
    std::vector<double> Transform() const override;
    // 实现 Clone 函数
    AnnBaseClass* Clone() const override;
    // Calculate，使用基类的输入输出
    double Calculate() const;
    
    // 构造函数
    explicit Neuron(const std::string& neuron_id = "");
    // 析构函数
    ~Neuron() = default;
    // 拷贝构造
    Neuron(const Neuron& other);
    // 禁止赋值构造
    Neuron& operator=(const Neuron&) = delete;
    // 通过移动语义构造神经元
    Neuron(Neuron&& other) noexcept;
    // 通过移动语义赋值神经元
    Neuron& operator=(Neuron&& other) noexcept;

    // 添加从当前神经元到目标神经元的连接
    void AddConnection(size_t to_layer_idx, size_t to_neuron_idx, double weight);
    // 获取所有输出连接信息
    const std::vector<std::tuple<size_t, size_t, double>>& GetOutgoingConnections() const noexcept;
    // 检查是否存在到指定神经元的连接
    bool HasConnectionTo(size_t layer_idx, size_t neuron_idx) const;
    // 获取到指定神经元的连接权重
    double GetConnectionWeight(size_t layer_idx, size_t neuron_idx) const;

    // 处理输入信号并产生输出(使用内部存储的输入)
    void Process();
    // 计算给定输入的输出值
    double Calculate(const std::vector<double>& inputs) const;
    
    // 添加一个输入突触(树突)
    void AddDendrite(double initial_weight = 1.0);
    // 移除指定索引的输入突触
    void RemoveDendrite(size_t index);
    // 清除所有输入突触
    void ClearDendrites();
    // 获取输入突触数量
    size_t DendriteSize() const noexcept;
    // 设置指定突触的权重
    void SetDendriteWeight(size_t index, double weight);
    
    // 配置神经元的细胞体
    void SetSoma(std::unique_ptr<SumFunction> sum_func,
                 std::unique_ptr<ActivationFunction> activation_func = nullptr);
    // 设置细胞体的偏置值
    void SetSomaBias(double bias);
    // 设置轴突(输出)权重
    void SetAxonWeight(double weight);
    
    // 检查神经元是否为空(无任何连接)
    bool IsEmpty() const noexcept;
    // 获取神经元ID
    const std::string& GetID() const noexcept;
    // 获取所有输入突触的权重
    std::vector<double> GetWeights() const;
    // 设置神经元偏置值
    void SetBias(double bias);
    // 设置神经元ID
    void SetID(const std::string& id);
    // 获取神经元偏置值
    double GetBias() const noexcept;
    // 获取激活函数引用
    const ActivationFunction& GetActivationFunction() const;
    // 获取活跃连接数量
    size_t GetActiveConnectionCount() const;

    // 添加输入连接
    void Add_incoming_connection(size_t from_layer_idx, size_t from_neuron_idx);
    // 获取输入连接
    const std::vector<std::pair<size_t, size_t>>& Get_incoming_connections() const noexcept;
    // 获取输入连接数量
    size_t Incoming_GetConnectionCount() const noexcept;
    // 获取输出连接数量
    size_t Outgoing_GetConnectionCount() const noexcept;
    // 获取总连接数量(输入+输出)
    size_t Total_GetConnectionCount() const noexcept;

    //-----------------------------------------------------------------------------
    // 【类名】ActivationType
    // 【功能】定义神经网络激活函数类型的枚举类
    // 【开发者及日期】李翔宇 2025.7.25
    // 【更改记录】
    //-----------------------------------------------------------------------------
    enum class ActivationType {
        LINEAR = 0,
        SIGMOID = 1,
        TANH = 2,
        RELU = 3
    };


    // 设置激活函数的方法声明
    void SetActivationFunction(ActivationFunctionPtr func);
    
    //-----------------------------------------------------------------------------
    // 【类名】iterator
    // 【功能】突触(Synapse)随机访问迭代器实现类
    // 【接口说明】
    //      1. 类型定义：
    //      - iterator_category: 随机访问迭代器类型
    //      - value_type: 迭代器值类型(Synapse)
    //      - difference_type: 指针差值类型
    //      - pointer: 指针类型
    //      - reference: 引用类型
    //      2. 核心操作：
    //      - operator*(): 解引用操作
    //      - operator->(): 成员访问操作
    //      - operator++(): 前置递增
    //      - operator++(int): 后置递增
    //      - operator==/!=: 相等性比较
    // 【开发者及日期】李翔宇 2025.7.25
    // 【更改记录】
    //-----------------------------------------------------------------------------
    class iterator {
    public:
        // 迭代器类型标签
        using iterator_category = std::random_access_iterator_tag;
        // 迭代器指向的值类型
        using value_type = Synapse;
        // 迭代器距离类型
        using difference_type = std::ptrdiff_t;
        // 指针类型
        using pointer = Synapse*;
        // 引用类型
        using reference = Synapse&;
        
        // 构造函数，用指针初始化迭代器
        explicit iterator(pointer ptr) : m_ptr(ptr) {
            //空
        }
        
        // 解引用操作符
        reference operator*() const { 
            return *m_ptr; 
        }
        // 成员访问操作符
        pointer operator->() { 
            return m_ptr; 
        }
        // 前缀递增操作符
        iterator& operator++() { 
            ++m_ptr; return *this; 
        }  
        // 后缀递增操作符
        iterator operator++(int) { 
            iterator tmp = *this; ++m_ptr; return tmp; 
        }
        // 相等比较操作符
        bool operator==(const iterator& other) const { 
            return m_ptr == other.m_ptr; 
        }
        // 不等比较操作符
        bool operator!=(const iterator& other) const { 
            return m_ptr != other.m_ptr; 
        }
        
    private:
        // 内部存储的指针
        pointer m_ptr;
    };
    // 返回指向起始位置的迭代器
    iterator begin();
    // 返回指向结束位置的迭代器
    iterator end();

    // 常量访问器
    // 获取所有树突连接
    const std::vector<Synapse>& GetDendrites() const noexcept;
    // 获取轴突连接
    const Synapse& GetAxon() const noexcept;
    // 获取细胞体
    const Soma& GetSoma() const noexcept;

    // 删除特定输入连接（来自指定神经元的连接）
    void Remove_incoming_connection(size_t from_layer_idx, size_t from_neuron_idx);
    // 删除特定输出连接（指向指定神经元的连接） 
    void Remove_outgoing_connection(size_t to_layer_idx, size_t to_neuron_idx);

    // 清除所有输入连接
    void Clear_incoming_connections();
    // 清除所有输出连接
    void Clear_outgoing_connections();
    
    // 设置是否有外部输入
    void SetHasExternalInput(bool has);
    // 检查是否有外部输入
    bool HasExternalInput() const;
    // 设置外部输入权重
    void Set_external_input_weight(double weight);
    // 获取外部输入权重
    double Get_external_input_weight() const;
    // 计算包含外部输入的激活值
    double Calculate_with_external_input(double weighted_input);

private:

    // 存储树突连接的容器
    std::vector<Synapse> m_dendrites;
    // 轴突连接
    Synapse m_axon;
    // 细胞体
    Soma m_soma;
    // 神经元ID
    std::string m_id;

    // 存储输入连接的容器
    std::vector<std::pair<size_t, size_t>> m_incoming_connections; // <layer_idx, neuron_idx>
    // 存储输出连接的容器（已在GetOutgoingConnections中使用）
    std::vector<std::tuple<size_t, size_t, double>> m_outgoing_connections; // <to_layer, to_neuron, weight>

    // 是否有外部输入标志
    bool m_HasExternalInput = false;
    // 外部输入权重值
    double m_rExternalInputWeight = 1.0;
    // 神经元索引
    size_t m_NeuronIndex;

    // 私有辅助函数
    // 验证树突索引有效性
    void Validate_dendrite_index(size_t index) const;
    // 准备计算
    void Prepare_computation(const std::vector<double>& inputs) const;

    // 激活函数指针
    ActivationFunctionPtr m_pActivationFunc;
    
};

#endif // NEURON_H