//---------------------------------------------------------------------
//【文件名】 SumFunction.cpp
//【功能模块和目的】 实现求和函数类
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------

#ifndef SUMFUNCTION_HPP
#define SUMFUNCTION_HPP

#include "AnnPreDeclare.hpp"
#include "AnnBaseClass.hpp"
#include <memory>
#include <vector>
#include <numeric>

//---------------------------------------------------------------------
//【类名】 SumFunction
//【功能】 求和函数抽象基类，定义神经网络中加权求和的计算规范
//【接口说明】
//    虚析构函数：
//      - 确保派生类对象能被正确销毁
//    纯虚函数：
//      - Calculate(): 计算输入信号的加权和
//      - Clone(): 创建函数对象的深拷贝
//【开发者及日期】 李翔宇 2025.7.25
//【更改记录】
//---------------------------------------------------------------------
class SumFunction {
public:
    //内嵌异常类
    class INVALID_INPUT : std::invalid_argument {
    public:
        INVALID_INPUT(const std::string& msg) : std::invalid_argument(msg) {}
    };
    //克隆函数，返回当前对象的深拷贝
    SumFunction* Clone() const; 
    //克隆实现，派生类必须实现
    virtual SumFunction* CloneImpl() const = 0;
    //虚析构函数
    virtual ~SumFunction() = default;
    //计算加权和(纯虚函数)
    virtual double Calculate(const std::vector<double>& inputs, double bias) const = 0;

};

//---------------------------------------------------------------------
//【类名】 StandardSumFunction
//【功能】 标准求和函数实现，计算输入信号的加权和加上偏置项
//【接口说明】
//    核心功能：
//      - Calculate(): 实现标准的加权求和计算(输入向量各元素之和加偏置)
//      - Clone(): 创建函数对象的深拷贝
//【开发者及日期】 李翔宇 2025.7.25
//【更改记录】
//---------------------------------------------------------------------
class StandardSumFunction : public SumFunction {
public:
    //默认构造函数
    StandardSumFunction() = default;
    //计算标准加权和
    double Calculate(const std::vector<double>& inputs, double bias) const override;
    //克隆当前对象
    std::unique_ptr<SumFunction> Clone() const;
    //克隆实现
    SumFunction* CloneImpl() const override;
};

//---------------------------------------------------------------------
//【类名】 L2RegularizedSum
//【功能】 带L2正则化的求和函数，用于防止神经网络过拟合
//【接口说明】
//    构造函数：
//      - 接收正则化系数lambda参数
//    核心功能：
//      - Calculate(): 计算带L2正则化项的加权和
//      - Clone(): 创建函数对象的深拷贝
//【开发者及日期】 李翔宇 2025.7.25
//【更改记录】
//---------------------------------------------------------------------
class L2RegularizedSum : public SumFunction {
public:
    //构造函数
    explicit L2RegularizedSum(double lambda = 0.01);
    //计算带L2正则化的加权和
    double Calculate(const std::vector<double>& inputs, double bias) const override;
    //克隆当前对象
    std::unique_ptr<SumFunction> Clone() const;
    //赋值操作符
    L2RegularizedSum& operator=(const L2RegularizedSum& other);
    //克隆实现
    SumFunction* CloneImpl() const override;
    
private:
    //正则化系数
    double m_rLambda;
};


//---------------------------------------------------------------------
//【类名】 WeightedSum
//【功能】 加权求和函数实现类，计算输入信号的加权和并加上偏置项
//【接口说明】
//    核心功能：
//      - Calculate(): 计算输入向量各元素之和加偏置值
//      - Clone(): 创建当前函数对象的深拷贝
//【开发者及日期】 李翔宇 2025.7.25
//---------------------------------------------------------------------
class WeightedSum : public SumFunction {
public:
    //默认构造函数
    WeightedSum() = default;
    //计算加权和
    double Calculate(const std::vector<double>& inputs, double bias) const override;
    //克隆当前对象
    std::unique_ptr<SumFunction> Clone() const;
    // 克隆实现
    SumFunction* CloneImpl() const override;
};


#endif