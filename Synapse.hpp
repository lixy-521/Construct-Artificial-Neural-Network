//---------------------------------------------------------------------
//【文件名】 Synapse.hpp
//【功能模块和目的】 实现突触类
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------

#ifndef SYNAPSE_H
#define SYNAPSE_H

#include "AnnBaseClass.hpp"
#include "SignalSource.hpp"
#include "SignalTarget.hpp"
#include "SumFunction.hpp"
#include "AllActivationFunction.hpp"

#include <stdexcept>
#include <cmath>
#include <memory>

//---------------------------------------------------------------------
//【类名】 Synapse
//【功能】 模拟神经元突触结构，负责信号的加权传输和处理
//【接口说明】
//    构造函数：
//      - 基础构造：仅初始化权重
//      - 完整构造：初始化权重、信号源、目标和轴突标志
//    信号传输：
//      - PropagateSignal(): 从源到目标的信号传播
//      - Transmit(): 纯信号计算处理
//    配置接口：
//      - 权重获取/设置
//      - 求和/激活函数设置
//    特殊特性：
//      - 轴突特殊处理（权重强制为1.0）
//      - 支持移动语义
//【开发者及日期】 李翔宇 2025.7.25
//【更改记录】
//---------------------------------------------------------------------
class Synapse : public AnnBaseClass {
public:
    // 构造函数
    explicit Synapse(double weight);
    // 完整构造函数
    explicit Synapse(double weight, SignalSource* source, SignalTarget* target, bool m_IsAxon);
    // 默认构造函数
    Synapse();
    // 克隆函数
    Synapse* Clone() const override;
    // 禁止拷贝构造
    Synapse(const Synapse&);
    // 禁止拷贝赋值
    Synapse& operator=(const Synapse&) = delete;
    // 移动构造函数
    Synapse(Synapse&& other) noexcept;
    // 移动赋值运算符
    Synapse& operator=(Synapse&& other) noexcept;

    // 获取当前突触权重
    double GetWeight() const;
    // 设置新的突触权重
    void SetWeight(double newWeight);
    // 检查当前突触是否为轴突
    bool IsAxon() const;
    // 传播信号从源到目标
    void PropagateSignal() const;

    // 设置求和函数
    void SetSum_function(std::unique_ptr<SumFunction> sum_func);
    // 设置激活函数
    void SetActivationFunction(std::unique_ptr<ActivationFunction> activation_func);

    // 计算并返回加权后的信号值
    double Transmit(double input) const;

protected:
    // 检查输入数据size是否满足要求
    bool IsValidInputs(const std::vector<double>& Inputs) const override;
    // 将输入转换为自身输出的变换
    std::vector<double> Transform() const override;

private:
    // 突触权重值
    double m_rWeight;
    // 信号源指针
    SignalSource* m_pSource;  // 不拥有所有权（保持原始指针）
    // 信号目标指针
    SignalTarget* m_pTarget;  // 不拥有所有权
    // 是否为轴突标志
    bool m_IsAxon; 
    // 求和函数指针
    std::unique_ptr<SumFunction> m_pSumFunction;   
    // 激活函数指针        
    std::unique_ptr<ActivationFunction> m_pActivationFunction; 
};

#endif // SYNAPSE_H