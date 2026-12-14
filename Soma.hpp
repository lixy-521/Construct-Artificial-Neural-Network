//---------------------------------------------------------------------
//【文件名】 Soma.hpp
//【功能模块和目的】 实现细胞体类
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------

#ifndef SOMA_H
#define SOMA_H

#include "AnnPreDeclare.hpp"
#include "AnnBaseClass.hpp"
#include "SumFunction.hpp"
#include "AllActivationFunction.hpp"

#include <memory>
#include <vector>
#include <stdexcept>


//---------------------------------------------------------------------
//【类名】 Soma
//【功能】 模拟神经元细胞体，负责输入信号的加权求和与激活函数处理
//【接口说明】
//    构造函数：
//      - 接收求和函数、激活函数和偏置值初始化
//    核心计算：
//      - Calculate(): 计算输入信号经加权求和和激活后的输出
//    偏置管理：
//      - SetBias(): 设置神经元偏置值
//      - GetBias(): 获取当前偏置值
//    函数设置：
//      - SetActivationFunction(): 设置激活函数
//      - SetSumFunction(): 设置求和函数
//      - GetActivationFunction(): 获取当前激活函数指针
//      - CloneActivationFunction(): 克隆当前激活函数
//【开发者及日期】 李翔宇 2025.7.25
//【更改记录】
//---------------------------------------------------------------------
class Soma : public AnnBaseClass {
public:
    // 构造函数
    Soma(std::unique_ptr<SumFunction> sumFunc,
         std::unique_ptr<ActivationFunction> activationFunc = nullptr,
         double bias = 0.0);
    
    // 克隆函数
    Soma* Clone() const override;
    // 拷贝构造
    Soma(const Soma& other);
    // 移动赋值运算符
    Soma& operator=(Soma&& other) noexcept;
    // 计算输出
    double Calculate(const std::vector<double>& inputs) const;
    // 设置神经元的偏置值
    void SetBias(double newBias);
    // 获取当前偏置值
    double GetBias() const noexcept;
    // 设置新的激活函数
    void SetActivationFunction(std::unique_ptr<ActivationFunction> func);
    // 设置新的求和函数
    void SetSumFunction(std::unique_ptr<SumFunction> func);

    // 获取当前激活函数指针（不转移所有权）
    ActivationFunction* GetActivationFunction() const noexcept;
    // 克隆当前激活函数（返回新实例）
    std::unique_ptr<ActivationFunction> CloneActivationFunction() const;



protected:
    // 检查输入数据size是否满足要求
    bool IsValidInputs(const std::vector<double>& Inputs) const override;
    // 将输入转换为自身输出的变换
    std::vector<double> Transform() const override;

private:
    // 求和函数指针
    std::unique_ptr<SumFunction> m_pSumFunction;
    // 激活函数指针
    std::unique_ptr<ActivationFunction> m_pActivationFunction;
    // 神经元偏置值
    double m_rBias;
};

#endif // SOMA_H