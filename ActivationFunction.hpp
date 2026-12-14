//---------------------------------------------------------------------
// 【文件名】 ActivationFunction.hpp
// 【功能模块和目的】 定义神经网络中常用的激活函数接口
// 【开发者及日期】 李翔宇 2025.7.24
// 【更改记录】 移除具体激活函数实现，保留接口定义 7.28
//---------------------------------------------------------------------

#ifndef ACTIVATION_FUNCTION_H
#define ACTIVATION_FUNCTION_H

#include "AnnPreDeclare.hpp"
#include "AnnBaseClass.hpp"
#include <string>
#include <cmath>
#include <memory>

//------------------------------------------------------------------------------
// 【类名】ActivationFunction
// 【功能】激活函数基类，定义了神经网络中常用的激活函数接口
// 【接口说明】
//    虚析构函数（可能做基类）
//    计算激活函数值的operator()重载
//    克隆函数，返回一个新的函数对象副本
//    获取导数的函数
//    获取函数名称的函数
//    纯虚函数，派生类必须实现
//    例如：Sigmoid、ReLU、Tanh等激活函数类可以继承此基类
//    这些派生类需要实现operator()、Clone()、derivative()和name()函数
// 【开发者及日期】 李翔宇2025.7.25
// 【更改记录】
//------------------------------------------------------------------------------
class ActivationFunction : public AnnBaseClass {
public:
    // 虚析构函数
    virtual ~ActivationFunction() = default;
    // 计算激活函数值
    virtual double operator()(double x) const = 0;
    // 克隆函数
    virtual std::unique_ptr<ActivationFunction> CloneFunction() const = 0;
    // 实现AnnBaseClass的Clone
    AnnBaseClass* Clone() const override;
    // 克隆激活函数对象
    virtual std::unique_ptr<ActivationFunction> CloneActivation() const = 0;
    // 计算导数
    virtual double Derivative(double x) const = 0;
    // 获取函数名称
    virtual std::string Name() const = 0;
    // 统一计算接口
    virtual double Calculate(double x) const;
    // 纯虚函数，派生类必须实现
    virtual std::unique_ptr<ActivationFunction> CloneActivationImpl() const = 0;

protected:
    // 验证输入（激活函数通常处理单个值）
    bool IsValidInputs(const std::vector<double>& Inputs) const override;
    // 转换输入到输出
    std::vector<double> Transform() const override;
};

#endif // ACTIVATION_FUNCTION_H


