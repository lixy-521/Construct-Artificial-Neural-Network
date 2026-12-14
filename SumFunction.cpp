//---------------------------------------------------------------------
//【文件名】 SumFunction.cpp
//【功能模块和目的】 实现求和函数类
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------

#include "SumFunction.hpp"

#include <numeric>  


SumFunction* SumFunction::Clone() const {
    return CloneImpl();
}

//---------------------------------------------------------------------
//【函数名称】 calculate (StandardSumFunction)
//【函数功能】 计算标准加权和（包含偏置）
//【参数】 
//     - inputs (输入参数): 输入信号向量
//     - bias (输入参数): 偏置值
//【返回值】 double: 加权和结果（包含偏置）
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
double StandardSumFunction::Calculate(const std::vector<double>& inputs, double bias) const {
    return std::accumulate(inputs.begin(), inputs.end(), bias);
}

//---------------------------------------------------------------------
//【函数名称】 clone (StandardSumFunction)
//【函数功能】 克隆标准求和函数对象
//【参数】 无
//【返回值】 std::unique_ptr<SumFunction>: 新的标准求和函数对象
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
std::unique_ptr<SumFunction> StandardSumFunction::Clone() const {
    return std::make_unique<StandardSumFunction>(*this);
}


//---------------------------------------------------------------------
//【函数名称】 L2RegularizedSum (构造函数)
//【函数功能】 创建L2正则化求和函数对象
//【参数】 
//     - lambda (输入参数): 正则化系数（默认0.01）
//【返回值】 无
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
L2RegularizedSum::L2RegularizedSum(double lambda) : m_rLambda(lambda) {
    //空
}

//---------------------------------------------------------------------
//【函数名称】 calculate (L2RegularizedSum)
//【函数功能】 计算带L2正则化的加权和
//【参数】 
//     - inputs (输入参数): 输入信号向量
//     - bias (输入参数): 偏置值
//【返回值】 double: 带L2正则化的加权和结果
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
double L2RegularizedSum::Calculate(const std::vector<double>& inputs, double bias) const {
    double sum = bias;
    double weightSum = 0.0;
    
    for (double input : inputs) {
        sum += input;
        weightSum += input * input;
    }
    
    return sum - m_rLambda * weightSum;
}

//---------------------------------------------------------------------
//【函数名称】 clone (L2RegularizedSum)
//【函数功能】 克隆L2正则化求和函数对象
//【参数】 无
//【返回值】 std::unique_ptr<SumFunction>: 新的L2正则化求和函数对象
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
std::unique_ptr<SumFunction> L2RegularizedSum::Clone() const {
    return std::make_unique<L2RegularizedSum>(*this);
}

//---------------------------------------------------------------------
//【函数名称】 operator= (拷贝赋值运算符)
//【函数功能】 实现L2正则化项的拷贝赋值操作
//【参数】 
//     - other [输入]: 源L2RegularizedSum对象(常量引用)
//【返回值】 L2RegularizedSum&: 返回当前对象的引用
//【开发者及日期】 未填写
//【更改记录】 
//---------------------------------------------------------------------
L2RegularizedSum& L2RegularizedSum::operator=(const L2RegularizedSum& other) {
    if (this != &other) {
        m_rLambda = other.m_rLambda;
    }
    return *this;
}

//---------------------------------------------------------------------
//【函数名称】 calculate (WeightedSum)
//【函数功能】 计算加权和（包含偏置）
//【参数】 
//     - inputs (输入参数): 输入信号向量
//     - bias (输入参数): 偏置值
//【返回值】 double: 加权和结果（包含偏置）
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
double WeightedSum::Calculate(const std::vector<double>& inputs, double bias) const {
    return std::accumulate(inputs.begin(), inputs.end(), 0.0) + bias;
}

//---------------------------------------------------------------------
//【函数名称】 clone (WeightedSum)
//【函数功能】 克隆加权求和函数对象
//【参数】 无
//【返回值】 std::unique_ptr<SumFunction>: 新的加权求和函数对象
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
std::unique_ptr<SumFunction> WeightedSum::Clone() const {
    return std::make_unique<WeightedSum>(*this);
}

//---------------------------------------------------------------------
//【函数名称】 StandardSumFunction::CloneImpl
//【函数功能】 实现标准求和函数的克隆操作
//【参数】 无
//【返回值】 新创建的标准求和函数对象指针
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
SumFunction* StandardSumFunction::CloneImpl() const {
    return new StandardSumFunction(*this);
}

//---------------------------------------------------------------------
//【函数名称】 L2RegularizedSum::CloneImpl
//【函数功能】 实现L2正则化求和函数的克隆操作
//【参数】 无
//【返回值】 新创建的L2正则化求和函数对象指针
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
SumFunction* L2RegularizedSum::CloneImpl() const {
    return new L2RegularizedSum(*this);
}

//---------------------------------------------------------------------
//【函数名称】 WeightedSum::CloneImpl
//【函数功能】 实现加权求和函数的克隆操作
//【参数】 无
//【返回值】 新创建的加权求和函数对象指针
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
SumFunction* WeightedSum::CloneImpl() const {
    return new WeightedSum(*this);
}