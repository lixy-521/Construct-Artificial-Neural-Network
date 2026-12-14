//---------------------------------------------------------------------
// 【文件名】 LinearActivation.hpp
// 【功能模块和目的】 线性激活函数
// 【开发者及日期】 李翔宇 2025.7.28
// 【更改记录】 
//---------------------------------------------------------------------

#ifndef LINEAR_ACTIVATION_H
#define LINEAR_ACTIVATION_H

#include "AllActivationFunction.hpp"

//------------------------------------------------------------------------------
// 【类名】LinearActivation
// 【功能】线性激活函数类，继承自ActivationFunction
// 【接口说明】
//    实现operator()直接返回输入值（f(x) = x）
//    实现derivative()返回固定值1（导数为1）
//    实现Clone()返回新对象
//    实现name()返回"linear"
//    例如：线性激活函数值为x
//    其导数为1
//------------------------------------------------------------------------------
class LinearActivation : public ActivationFunction{
public:
    // 计算线性激活函数值
    double operator()(double x) const override;
    // 计算线性激活函数的导数
    double Derivative(double x) const override;
    // 克隆函数，返回一个新的LinearActivation对象
    std::unique_ptr<ActivationFunction> CloneActivationImpl() const override;
    // 获取函数名称
    std::string Name() const override;
    // 克隆当前激活函数对象（接口函数）
    std::unique_ptr<ActivationFunction> CloneFunction() const override;
    // 实现AnnBaseClass的克隆接口，返回当前激活函数对象的副本
    std::unique_ptr<ActivationFunction> CloneActivation() const override;
};

#endif // LINEAR_ACTIVATION_H