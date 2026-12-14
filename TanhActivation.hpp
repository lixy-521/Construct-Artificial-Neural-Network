//---------------------------------------------------------------------
// 【文件名】 TanhActivation.cpp
// 【功能模块和目的】 Tanh激活函数实现
// 【开发者及日期】 李翔宇 2025.7.28
// 【更改记录】 
//---------------------------------------------------------------------

#ifndef TANH_ACTIVATION_H
#define TANH_ACTIVATION_H

#include "AllActivationFunction.hpp"

//------------------------------------------------------------------------------
// 【类名】TanhActivation
// 【功能】Tanh激活函数类，继承自ActivationFunction
// 【接口说明】
//    重载operator()计算Tanh函数值
//    实现Clone()函数返回新的TanhActivation对象
//    实现derivative()函数计算Tanh函数的导数
//    实现name()函数返回函数名称
//    例如：Tanh激活函数值为(e^x - e^-x)/(e^x + e^-x)
//    其导数为1 - Tanh^2(x)
//------------------------------------------------------------------------------
class TanhActivation : public ActivationFunction{
public:
    // 计算Tanh激活函数值
    double operator()(double x) const override;
    // 计算Tanh激活函数的导数
    double Derivative(double x) const override;
    // 克隆函数，返回一个新的TanhActivation对象
    std::unique_ptr<ActivationFunction> CloneActivationImpl() const override;
    // 获取函数名称
    std::string Name() const override;
    // 克隆当前激活函数对象（接口函数）
    std::unique_ptr<ActivationFunction> CloneFunction() const override;
    // 实现AnnBaseClass的克隆接口，返回当前激活函数对象的副本
    std::unique_ptr<ActivationFunction> CloneActivation() const override;
};

#endif // TANH_ACTIVATION_H