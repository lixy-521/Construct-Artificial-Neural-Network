//---------------------------------------------------------------------
// 【文件名】 ReLUActivation.hpp
// 【功能模块和目的】 RELU激活函数
// 【开发者及日期】 李翔宇 2025.7.28
// 【更改记录】 
//---------------------------------------------------------------------

#ifndef RELU_ACTIVATION_H
#define RELU_ACTIVATION_H

#include "AllActivationFunction.hpp"

//------------------------------------------------------------------------------
// 【类名】ReLUActivation
// 【功能】ReLU激活函数类，继承自ActivationFunction
// 【接口说明】
//    重载operator()计算ReLU函数值
//    实现Clone()函数返回新的ReLUActivation对象
//    实现derivative()函数计算ReLU函数的导数
//    实现name()函数返回函数名称
//    例如：ReLU激活函数值为max(0, x)
//    其导数为x>0时1，否则0
//------------------------------------------------------------------------------
class ReLUActivation : public ActivationFunction{
public:
    // 计算ReLU激活函数值
    double operator()(double x) const override;
    // 计算ReLU激活函数的导数
    double Derivative(double x) const override;
    // 克隆函数，返回一个新的ReLUActivation对象
    std::unique_ptr<ActivationFunction> CloneActivationImpl() const override;
    // 获取函数名称
    std::string Name() const override;
    // 克隆当前激活函数对象（接口函数）
    std::unique_ptr<ActivationFunction> CloneFunction() const override;
    // 实现AnnBaseClass的克隆接口，返回当前激活函数对象的副本
    std::unique_ptr<ActivationFunction> CloneActivation() const override;  
};

#endif // RELU_ACTIVATION_H