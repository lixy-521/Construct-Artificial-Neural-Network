//---------------------------------------------------------------------
//【文件名】 Synapse.cpp
//【功能模块和目的】 实现突触类
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------

#include "SignalSource.hpp"
#include "SignalTarget.hpp"
#include "Synapse.hpp"

#include <stdexcept>
#include <cmath>
#include <string>

//---------------------------------------------------------------------
// 【函数名称】 Synapse::Synapse
// 【函数功能】 突触类构造函数，初始化突触权重和相关组件
// 【参数】 
//     [in] weight - 突触初始权重值
// 【返回值】 无
// 【开发者及日期】 李翔宇 2025.7.28
// 【更改记录】 
//---------------------------------------------------------------------
Synapse::Synapse(double weight) 
    : m_rWeight(weight),          
      m_pSource(nullptr),          
      m_pTarget(nullptr),        
      m_IsAxon(false),             
      m_pSumFunction(std::make_unique<StandardSumFunction>()),     
      m_pActivationFunction(std::make_unique<LinearActivation>())  {
    // 轴突权重必须为1.0的严格校验
    if (m_IsAxon && std::abs(weight - 1.0) > 1e-8) {
        throw std::invalid_argument("Axon weight must be 1.0");
    }
}

//---------------------------------------------------------------------
//【函数名称】 Synapse (移动构造函数)
//【函数功能】 通过移动语义构造突触对象
//【参数】 
//     - other (输入参数): 源突触对象(右值引用)
//【返回值】 无
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
Synapse::Synapse(Synapse&& other) noexcept
    : m_rWeight(other.m_rWeight),
      m_pSource(other.m_pSource),
      m_pTarget(other.m_pTarget),
      m_IsAxon(other.m_IsAxon),
      m_pSumFunction(std::move(other.m_pSumFunction)),
      m_pActivationFunction(std::move(other.m_pActivationFunction)){
    other.m_pSource = nullptr;
    other.m_pTarget = nullptr;
}

//---------------------------------------------------------------------
//【函数名称】 operator= (移动赋值运算符)
//【函数功能】 通过移动语义赋值突触对象
//【参数】 
//     - other (输入参数): 源突触对象(右值引用)
//【返回值】 Synapse&: 当前对象引用
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
Synapse& Synapse::operator=(Synapse&& other) noexcept {
    if (this != &other) {
        m_rWeight = other.m_rWeight;
        m_pSource = other.m_pSource;
        m_pTarget = other.m_pTarget;
        m_IsAxon = other.m_IsAxon;
        m_pSumFunction = std::move(other.m_pSumFunction);
        m_pActivationFunction = std::move(other.m_pActivationFunction);
        other.m_pSource = nullptr;
        other.m_pTarget = nullptr;
    }
    return *this;
}

//---------------------------------------------------------------------
//【函数名称】 Synapse::Synapse (拷贝构造函数)
//【函数功能】 创建突触对象的深拷贝，包括克隆函数对象
//【参数】 
//     - other (输入参数): 要拷贝的源突触对象
//【返回值】 无
//【开发者及日期】 李翔宇 2025.7.30
//【更改记录】 
//---------------------------------------------------------------------
Synapse::Synapse(const Synapse& other)
    : AnnBaseClass(other),  // 拷贝基类部分
      m_rWeight(other.m_rWeight),
      m_pSource(other.m_pSource),  // 注意：原始指针是浅拷贝
      m_pTarget(other.m_pTarget),
      m_IsAxon(other.m_IsAxon)
{
    // 克隆函数对象（如果存在）
    if (other.m_pSumFunction) {
        m_pSumFunction.reset(other.m_pSumFunction->Clone());
    }
    else {
        m_pSumFunction = nullptr;
    }
    
    if (other.m_pActivationFunction) {
        auto *raw_ptr = other.m_pActivationFunction->Clone();
        m_pActivationFunction.reset(dynamic_cast<ActivationFunction *>(raw_ptr));
        if (!m_pActivationFunction){
            delete raw_ptr; // 避免内存泄漏
            throw std::runtime_error("Clone returned wrong type");
        }
    } else {
        m_pActivationFunction = nullptr;
    }
}

//---------------------------------------------------------------------
//【函数名称】 Synapse::Synapse (默认构造函数)
//【函数功能】 创建突触对象并使用默认值初始化
//【参数】 无
//【返回值】 无
//【开发者及日期】 李翔宇 2025.7.30
//【更改记录】 
//---------------------------------------------------------------------
Synapse::Synapse() 
    : m_rWeight(1.0),          // 默认权重1.0
      m_pSource(nullptr),      // 默认无信号源
      m_pTarget(nullptr),      // 默认无信号目标
      m_IsAxon(false),         // 默认非轴突
      m_pSumFunction(std::make_unique<StandardSumFunction>()),     // 默认标准求和函数
      m_pActivationFunction(std::make_unique<LinearActivation>())  // 默认线性激活函数
{
    //空
}


//---------------------------------------------------------------------
//【函数名称】 Synapse (带参构造函数)
//【函数功能】 创建突触对象并初始化权重、信号源和目标
//【参数】 
//     - weight (输入参数): 突触权重
//     - source (输入参数): 信号源指针
//     - target (输入参数): 信号目标指针
//     - m_IsAxon (输入参数): 是否为轴突(默认false)
//【返回值】 无
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
Synapse::Synapse(double weight, SignalSource* source, SignalTarget* target, bool m_IsAxon) 
: m_rWeight(weight), m_pSource(source), m_pTarget(target), m_IsAxon(m_IsAxon),
  m_pSumFunction(std::make_unique<StandardSumFunction>()),
  m_pActivationFunction(std::make_unique<LinearActivation>())
{
    // 验证轴突权重必须为1.0（允许浮点误差）
    if (m_IsAxon && std::abs(weight - 1.0) > 1e-8) {
        throw std::invalid_argument(
            "Axon synapse weight must be exactly 1.0 (got " + 
            std::to_string(weight) + ")"
        );
    }

    // 验证指针有效性
    if (source == nullptr) {
        throw std::invalid_argument("Signal source cannot be null");
    }
    if (target == nullptr) {
        throw std::invalid_argument("Signal target cannot be null");
    }

    // 验证权重有效性
    if (std::isnan(weight) || std::isinf(weight)) {
        throw std::invalid_argument(
            "Synapse weight cannot be NaN or infinite (got " + 
            std::to_string(weight) + ")"
        );
    }
}

//---------------------------------------------------------------------
//【函数名称】 Synapse::Clone
//【函数功能】 创建当前突触对象的深拷贝
//【参数】 无
//【返回值】 Synapse*: 新创建的突触对象指针
//【开发者及日期】 李翔宇 2025.7.30
//【更改记录】 
//---------------------------------------------------------------------
Synapse* Synapse::Clone() const {
    return new Synapse(*this);  // 使用拷贝构造函数创建新对象
}

//---------------------------------------------------------------------
//【函数名称】 Synapse::IsValidInputs
//【函数功能】 验证输入数据是否符合突触处理要求
//【参数】 
//     - Inputs (输入参数): 待验证的输入数据向量
//【返回值】 bool: 输入是否有效（突触要求单个输入值）
//【开发者及日期】 李翔宇 2025.7.30
//【更改记录】 
//---------------------------------------------------------------------
bool Synapse::IsValidInputs(const std::vector<double>& Inputs) const {
    // Synapse expects exactly one input value
    return Inputs.size() == 1;
}

//---------------------------------------------------------------------
//【函数名称】 Synapse::Transform
//【函数功能】 将输入数据转换为输出数据（调用Transmit处理单个输入）
//【参数】 无（使用基类中的Inputs成员）
//【返回值】 std::vector<double>: 包含单个输出值的向量
//【开发者及日期】 李翔宇 2025.7.30
//【更改记录】 
//---------------------------------------------------------------------
std::vector<double> Synapse::Transform() const {
    if (Inputs.empty()) {
        throw std::runtime_error("No input available for transformation");
    }
    return {Transmit(Inputs[0])};  // 处理单个输入并返回结果
}

//---------------------------------------------------------------------
//【函数名称】 SetSum_function
//【函数功能】 设置求和函数
//【参数】 
//     - sum_func (输入参数): 求和函数指针(必需)
//【返回值】 无
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
void Synapse::SetSum_function(std::unique_ptr<SumFunction> sum_func) {
    if (!sum_func) {
        throw std::invalid_argument("Sum function cannot be null");
    }
    m_pSumFunction = std::move(sum_func);
}

//---------------------------------------------------------------------
//【函数名称】 SetActivationFunction
//【函数功能】 设置激活函数
//【参数】 
//     - activation_func (输入参数): 激活函数指针(可选)
//【返回值】 无
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
void Synapse::SetActivationFunction(std::unique_ptr<ActivationFunction> activation_func) {
    m_pActivationFunction = activation_func ? std::move(activation_func) 
                                          : std::make_unique<LinearActivation>();
}

//---------------------------------------------------------------------
//【函数名称】 transmit
//【函数功能】 传输信号(加权计算并应用激活函数)
//【参数】 
//     - input (输入参数): 输入信号值
//【返回值】 double: 处理后的信号值
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
double Synapse::Transmit(double input) const {
    if (std::isnan(input)) {
        throw std::invalid_argument("Input signal cannot be NaN");
    }
    
    // 1. 加权计算
    double weighted = input * m_rWeight;
    
    // 2. 应用激活函数
    return (*m_pActivationFunction)(weighted);
}

//---------------------------------------------------------------------
//【函数名称】 getWeight
//【函数功能】 获取当前突触权重
//【参数】 无
//【返回值】 double: 当前权重值
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------   
double Synapse::GetWeight() const { 
    return m_rWeight; 
}

//---------------------------------------------------------------------
//【函数名称】 setWeight
//【函数功能】 设置突触权重(轴突不可修改)
//【参数】 
//     - newWeight (输入参数): 新权重值
//【返回值】 无
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------  
void Synapse::SetWeight(double newWeight) {
    if (m_IsAxon) 
        throw std::logic_error("Cannot modify axon weight");
    if (std::isnan(newWeight)) 
        throw std::invalid_argument("Invalid weight");
    m_rWeight = newWeight;
}

//---------------------------------------------------------------------
//【函数名称】 IsAxon
//【函数功能】 检查是否为轴突
//【参数】 无
//【返回值】 bool: 是否为轴突
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------   
bool Synapse::IsAxon() const { 
    return m_IsAxon; 
}
    
//---------------------------------------------------------------------
//【函数名称】 propagateSignal
//【函数功能】 传导信号(从源获取信号，处理后传递给目标)
//【参数】 无
//【返回值】 无
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------  
void Synapse::PropagateSignal() const {
    if (!m_pSource || !m_pTarget) {
        throw std::runtime_error("Invalid source or target");
    }
    
    // 1. 获取源信号
    double input = m_pSource->GetSignal();
    
    // 2. 传输信号（包含加权和激活）
    double output = Transmit(input);
    
    // 3. 传递给目标
    m_pTarget->ReceiveSignal(output);
}