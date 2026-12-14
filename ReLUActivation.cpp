//---------------------------------------------------------------------
// 【文件名】 ReLUActivation.cpp
// 【功能模块和目的】 ReLU激活函数实现
// 【开发者及日期】 李翔宇 2025.7.28
// 【更改记录】 
//---------------------------------------------------------------------

#include "ReLUActivation.hpp"
#include <algorithm>


//---------------------------------------------------------------------
//【函数名称】 operator()
//【函数功能】 计算ReLU激活函数值
//【参数】 x [输入] - 待计算的输入值
//【返回值】 double - ReLU计算结果（max(0,x)）
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------
double ReLUActivation::operator()(double x) const{
    return std::max(0.0, x);
}

//---------------------------------------------------------------------
//【函数名称】 Derivative
//【函数功能】 计算ReLU激活函数的导数值
//【参数】 x [输入] - 待计算的输入值
//【返回值】 double - ReLU导数结果（x>0时为1，否则为0）
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------
double ReLUActivation::Derivative(double x) const{
    return x > 0.0 ? 1.0 : 0.0;
}

//---------------------------------------------------------------------
//【函数名称】 Clone
//【函数功能】 克隆当前激活函数对象
//【参数】 无
//【返回值】 unique_ptr<ActivationFunction> - 新创建的ReLU激活函数对象
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------
std::unique_ptr<ActivationFunction> ReLUActivation::CloneActivationImpl() const{
    return std::make_unique<ReLUActivation>(*this);
}

//---------------------------------------------------------------------
//【函数名称】 Name
//【函数功能】 获取激活函数名称标识
//【参数】 无
//【返回值】 string - "linear"字符串标识
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------
std::string ReLUActivation::Name() const{
    return "relu";
}

//---------------------------------------------------------------------
//【函数名称】 CloneFunction
//【函数功能】 创建并返回当前ReLU激活函数对象的深拷贝
//【参数】 无
//【返回值】 std::unique_ptr<ActivationFunction> - 包含新ReLUActivation对象的智能指针
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------
std::unique_ptr<ActivationFunction> ReLUActivation::CloneFunction() const {
    return std::make_unique<ReLUActivation>(*this);
}

//---------------------------------------------------------------------
//【函数名称】 CloneActivation
//【函数功能】 创建并返回当前ReLU激活函数对象的深拷贝（与CloneFunction功能相同）
//【参数】 无
//【返回值】 std::unique_ptr<ActivationFunction> - 包含新ReLUActivation对象的智能指针
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------
std::unique_ptr<ActivationFunction> ReLUActivation::CloneActivation() const {
    return std::make_unique<ReLUActivation>(*this);
}