//---------------------------------------------------------------------
//【文件名】 AnnBaseClass.cpp
//【功能模块和目的】 定义神经网络基类，提供通用接口和异常处理
//【开发者及日期】 范静涛,李翔宇 on 2025/7/30.
//【更改记录】 
//---------------------------------------------------------------------

#include "AnnBaseClass.hpp"
#include <vector>
using namespace std;

//---------------------------------------------------------------------
//【函数名称】 AnnBaseClass (拷贝构造函数)
//【函数功能】 拷贝构造AnnBaseClass对象
//【参数】 Source (输入参数): 源对象
//【返回值】 无
//【开发者及日期】 范静涛,李翔宇 on 2025/7/30.
//【更改记录】 
//---------------------------------------------------------------------
AnnBaseClass::AnnBaseClass(const AnnBaseClass& Source){
    m_Inputs  = Source.Inputs;
    m_Outputs = Source.Outputs;
}

//---------------------------------------------------------------------
//【函数名称】 operator= (赋值运算符重载)
//【函数功能】 赋值AnnBaseClass对象
//【参数】 Source (输入参数): 源对象
//【返回值】 AnnBaseClass&: 当前对象引用
//【开发者及日期】 范静涛,李翔宇 on 2025/7/30.
//【更改记录】 
//---------------------------------------------------------------------
AnnBaseClass& AnnBaseClass::operator=(const AnnBaseClass& Source){
    if (this != &Source) {
        m_Inputs  = Source.Inputs;
        m_Outputs = Source.Outputs;
    }
    return *this;
}

//---------------------------------------------------------------------
//【函数名称】 Forward
//【函数功能】 前向传播计算
//【参数】 Inputs (输入参数): 输入向量
//【返回值】 无
//【开发者及日期】 范静涛,李翔宇 on 2025/7/30.
//【更改记录】 
//---------------------------------------------------------------------
void AnnBaseClass::Forward(const vector<double>& Inputs){
    if (!IsValidInputs(Inputs)) {
        throw INVALID_INPUT_SIZE(Inputs.size());
    }
    m_Inputs  = Inputs;
    m_Outputs = Transform();
}