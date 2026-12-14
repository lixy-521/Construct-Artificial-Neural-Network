//---------------------------------------------------------------------
// 【文件名】 TanhActivation.cpp
// 【功能模块和目的】 Tanh激活函数实现
// 【开发者及日期】 李翔宇 2025.7.28
// 【更改记录】 
//---------------------------------------------------------------------

#include "TanhActivation.hpp"
#include <cmath>


//---------------------------------------------------------------------
//【函数名称】 operator()
//【函数功能】 计算Tanh激活函数值
//【参数】 x [输入] - 待计算的输入值
//【返回值】 double - Tanh计算结果，范围(-1,1)
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------
double TanhActivation::operator()(double x) const{
    return std::tanh(x); // 标准库实现更精确
}

//---------------------------------------------------------------------
//【函数名称】 Derivative
//【函数功能】 计算Tanh激活函数的导数值
//【参数】 x [输入] - 待计算的输入值
//【返回值】 double - Tanh导数计算结果
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------
double TanhActivation::Derivative(double x) const{
    double t = (*this)(x);
    return 1.0 - t * t;
}

//---------------------------------------------------------------------
//【函数名称】 Clone
//【函数功能】 克隆当前激活函数对象
//【参数】 无
//【返回值】 unique_ptr<ActivationFunction> - 新创建的Tanh激活函数对象
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------
std::unique_ptr<ActivationFunction> TanhActivation::CloneActivationImpl() const{
    return std::make_unique<TanhActivation>(*this);
}

//---------------------------------------------------------------------
//【函数名称】 Name
//【函数功能】 获取激活函数名称标识
//【参数】 无
//【返回值】 string - "tanh"字符串标识
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------
std::string TanhActivation::Name() const{
    return "tanh";
}

//---------------------------------------------------------------------
//【函数名称】 CloneFunction
//【函数功能】 创建并返回当前激活函数对象的深拷贝
//【参数】 无
//【返回值】 std::unique_ptr<ActivationFunction> - 包含新TanhActivation对象的智能指针
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------
std::unique_ptr<ActivationFunction> TanhActivation::CloneFunction() const {
    return std::make_unique<TanhActivation>(*this);
}

//---------------------------------------------------------------------
//【函数名称】 CloneActivation
//【函数功能】 创建并返回当前激活函数对象的深拷贝（与CloneFunction功能相同）
//【参数】 无
//【返回值】 std::unique_ptr<ActivationFunction> - 包含新TanhActivation对象的智能指针
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------
std::unique_ptr<ActivationFunction> TanhActivation::CloneActivation() const {
    return std::make_unique<TanhActivation>(*this);
}