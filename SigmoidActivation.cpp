//---------------------------------------------------------------------
// 【文件名】 SigmoidActivation.cpp
// 【功能模块和目的】 Sigmoid激活函数
// 【开发者及日期】 李翔宇 2025.7.28
// 【更改记录】 
//---------------------------------------------------------------------

#include "SigmoidActivation.hpp"
#include <cmath>


//---------------------------------------------------------------------
//【函数名称】 operator()
//【函数功能】 计算Sigmoid激活函数值
//【参数】 x [输入] - 待计算的输入值
//【返回值】 double - Sigmoid计算结果，范围(0,1)
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------
double SigmoidActivation::operator()(double x) const{
    return 1.0 / (1.0 + std::exp(-x));
}

//---------------------------------------------------------------------
//【函数名称】 Derivative
//【函数功能】 计算Sigmoid激活函数的导数值
//【参数】 x [输入] - 待计算的输入值
//【返回值】 double - Sigmoid导数计算结果
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------
double SigmoidActivation::Derivative(double x) const{
    double s = (*this)(x);
    return s * (1.0 - s);
}

//---------------------------------------------------------------------
//【函数名称】 Clone
//【函数功能】 克隆当前激活函数对象
//【参数】 无
//【返回值】 unique_ptr<ActivationFunction> - 新创建的Sigmoid激活函数对象
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------
std::unique_ptr<ActivationFunction> SigmoidActivation::CloneActivationImpl() const{
    return std::make_unique<SigmoidActivation>(*this);
}

//---------------------------------------------------------------------
//【函数名称】 Name
//【函数功能】 获取激活函数名称标识
//【参数】 无
//【返回值】 string - "sigmoid"字符串标识
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------
std::string SigmoidActivation::Name() const{
    return "sigmoid";
}

//---------------------------------------------------------------------
//【函数名称】 CloneFunction
//【函数功能】 创建并返回当前Sigmoid激活函数对象的深拷贝
//【参数】 无
//【返回值】 std::unique_ptr<ActivationFunction> - 包含新SigmoidActivation对象的智能指针
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------
std::unique_ptr<ActivationFunction> SigmoidActivation::CloneFunction() const {
    return std::make_unique<SigmoidActivation>(*this);
}

//---------------------------------------------------------------------
//【函数名称】 CloneActivation
//【函数功能】 创建并返回当前Sigmoid激活函数对象的深拷贝（与CloneFunction功能相同）
//【参数】 无
//【返回值】 std::unique_ptr<ActivationFunction> - 包含新SigmoidActivation对象的智能指针
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------
std::unique_ptr<ActivationFunction> SigmoidActivation::CloneActivation() const {
    return std::make_unique<SigmoidActivation>(*this);
}
