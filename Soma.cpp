//---------------------------------------------------------------------
//【文件名】 Soma.cpp
//【功能模块和目的】 实现细胞体类
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------

#include "Soma.hpp"
#include "SumFunction.hpp"    
#include "ActivationFunction.hpp" 

#include <cmath>
#include <memory>

//---------------------------------------------------------------------
//【函数名称】 operator= (移动赋值运算符)
//【函数功能】 移动赋值Soma对象
//【参数】 other (输入参数): 源对象
//【返回值】 Soma&: 当前对象引用
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
Soma& Soma::operator=(Soma&& other) noexcept {
    if (this != &other) {
        m_pSumFunction = std::move(other.m_pSumFunction);
        m_pActivationFunction = std::move(other.m_pActivationFunction);
        m_rBias = other.m_rBias;
    }
    return *this;
}

//---------------------------------------------------------------------
//【函数名称】 Soma (拷贝构造函数)
//【函数功能】 拷贝构造Soma对象
//【参数】 other (输入参数): 源对象
//【返回值】 无
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
Soma::Soma(const Soma& other)
    : m_pSumFunction(other.m_pSumFunction ? 
                    std::unique_ptr<SumFunction>(
                        dynamic_cast<SumFunction*>(other.m_pSumFunction->Clone())
                    ) : nullptr),
      m_pActivationFunction(other.m_pActivationFunction ? 
                          std::unique_ptr<ActivationFunction>(
                              dynamic_cast<ActivationFunction*>(other.m_pActivationFunction->Clone())
                          ) : nullptr),
      m_rBias(other.m_rBias){
    if (other.m_pSumFunction && !m_pSumFunction) {
        throw std::runtime_error("Failed to clone sum function - type mismatch");
    }
    if (other.m_pActivationFunction && !m_pActivationFunction) {
        throw std::runtime_error("Failed to clone activation function - type mismatch");
    }
}
//---------------------------------------------------------------------
//【函数名称】 Soma (构造函数)
//【函数功能】 创建细胞体对象并初始化求和函数、激活函数和偏置值
//【参数】 
//     - sumFunc (输入参数): 求和函数指针(必需)
//     - activationFunc (输入参数): 激活函数指针(可选)
//     - bias (输入参数): 初始偏置值(默认0.0)
//【返回值】 无
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
Soma::Soma(std::unique_ptr<SumFunction> sumFunc,
           std::unique_ptr<ActivationFunction> activationFunc,
           double bias)
    : m_pSumFunction(std::move(sumFunc)),
      m_pActivationFunction(activationFunc ? std::move(activationFunc) 
                                         : std::make_unique<LinearActivation>()),
      m_rBias(bias) {
    if (!m_pSumFunction) {
        throw std::invalid_argument("Sum function cannot be null");
    }
}

//---------------------------------------------------------------------
//【函数名称】 Clone
//【函数功能】 克隆当前Soma对象
//【参数】 无
//【返回值】 Soma*: 克隆的新对象指针
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
Soma* Soma::Clone() const {
    // 克隆求和函数（返回 unique_ptr<SumFunction>）
    auto clonedSumFunc = m_pSumFunction ? m_pSumFunction->Clone() : nullptr;
    
    // 克隆激活函数（已经是 unique_ptr<ActivationFunction>）
    std::unique_ptr<ActivationFunction> clonedActivationFunc;
    if (m_pActivationFunction) {
        clonedActivationFunc = m_pActivationFunction->CloneActivation();
    }
    
    // 使用 std::unique_ptr 构造 Soma
    return new Soma(
        std::unique_ptr<SumFunction>(clonedSumFunc),  // 将裸指针转为 unique_ptr
        std::move(clonedActivationFunc),
        m_rBias
    );
}

//---------------------------------------------------------------------
//【函数名称】 IsValidInputs
//【函数功能】 检查输入数据是否有效
//【参数】 
//     - Inputs (输入参数): 输入向量
//【返回值】 bool: 输入是否有效
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
bool Soma::IsValidInputs(const std::vector<double>& Inputs) const {
    // Soma可以接受任何非空输入
    return !Inputs.empty();
}


//---------------------------------------------------------------------
//【函数名称】 calculate
//【函数功能】 计算细胞体输出(加权和+激活函数)
//【参数】 
//     - inputs (输入参数): 输入信号向量
//【返回值】 double: 细胞体输出值
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
double Soma::Calculate(const std::vector<double>& inputs) const {
    // 计算加权和（包含偏置）
    double weightedSum = m_pSumFunction->Calculate(inputs, m_rBias);
    
    // 应用激活函数
    return m_pActivationFunction->Calculate(weightedSum);
}

//---------------------------------------------------------------------
//【函数名称】 Transform
//【函数功能】 将输入转换为输出
//【参数】 无
//【返回值】 vector<double>: 输出向量
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
std::vector<double> Soma::Transform() const {
    // 确保有输入数据
    if (this->Inputs.empty()) {
        throw std::runtime_error("No input available for transformation");
    }
    // 使用Calculate方法处理基类的输入数据
    return {Calculate(this->Inputs)};
}


//---------------------------------------------------------------------
//【函数名称】 setBias
//【函数功能】 设置细胞体偏置值
//【参数】 
//     - newBias (输入参数): 新的偏置值
//【返回值】 无
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
void Soma::SetBias(double newBias) {
    if (std::isnan(newBias)) {
        throw std::invalid_argument("Bias cannot be NaN");
    }
    m_rBias = newBias;
}

//---------------------------------------------------------------------
//【函数名称】 getBias
//【函数功能】 获取当前偏置值
//【参数】 无
//【返回值】 double: 当前偏置值
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
double Soma::GetBias() const noexcept {
    return m_rBias;
}

//---------------------------------------------------------------------
//【函数名称】 setActivationFunction
//【函数功能】 设置激活函数
//【参数】 
//     - func (输入参数): 激活函数指针(可选)
//【返回值】 无
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
void Soma::SetActivationFunction(std::unique_ptr<ActivationFunction> func) {
    m_pActivationFunction = func ? std::move(func) 
                               : std::make_unique<LinearActivation>();
}

//---------------------------------------------------------------------
//【函数名称】 setSumFunction
//【函数功能】 设置求和函数
//【参数】 
//     - func (输入参数): 求和函数指针(必需)
//【返回值】 无
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
void Soma::SetSumFunction(std::unique_ptr<SumFunction> func) {
    if (!func) {
        throw std::invalid_argument("Sum function cannot be null");
    }
    m_pSumFunction = std::move(func);
}

//---------------------------------------------------------------------
//【函数名称】 GetActivationFunction
//【函数功能】 获取当前激活函数指针(不转移所有权)
//【参数】 无
//【返回值】 ActivationFunction*: 激活函数指针
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
ActivationFunction* Soma::GetActivationFunction() const noexcept {
    return m_pActivationFunction.get();
}

//---------------------------------------------------------------------
//【函数名称】 clone_activation_function
//【函数功能】 克隆当前激活函数(转移所有权)
//【参数】 无
//【返回值】 std::unique_ptr<ActivationFunction>: 激活函数指针
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
std::unique_ptr<ActivationFunction> Soma::CloneActivationFunction() const {
    if (!m_pActivationFunction) {
        return nullptr;
    }
    return m_pActivationFunction->CloneActivation();
}