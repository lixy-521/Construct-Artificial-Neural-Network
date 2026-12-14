//---------------------------------------------------------------------
//【文件名】 AnnBaseClass.hpp
//【功能模块和目的】 定义神经网络基类，提供通用接口和异常处理
//【开发者及日期】 范静涛,李翔宇 on 2025/7/30.
//【更改记录】 
//---------------------------------------------------------------------


#ifndef AnnBaseClass_hpp
#define AnnBaseClass_hpp


#include "AnnPreDeclare.hpp"
//size_t所属头文件
#include <cstddef>
#include <exception>
#include <vector>
#include <stdexcept>
using namespace std;

class AnnBaseClass{
public:
    //内嵌异常类
    class INVALID_INPUT_SIZE : std::out_of_range{
    public:
        INVALID_INPUT_SIZE(size_t Size) : std::out_of_range(
            string("Size ")
            + to_string(Size)
            + string(" is out of range")) {
        }
    };
    //--------------------------------------------------------
    //必要的构造、析构、赋值行为
    //--------------------------------------------------------
    //无参构造函数，编辑器默认实现
    AnnBaseClass() = default;
    //拷贝构造函数，因为本类有引用性成员，=default会导致初始化错误,20250728修正
    AnnBaseClass(const AnnBaseClass& Source);
    //赋值运算符overload
    AnnBaseClass& operator=(const AnnBaseClass& Source);
    //虚析构函数，编辑器默认实现
    virtual ~AnnBaseClass() = default;
    //纯虚克隆函数，约束所有派生类都必须可以无需参数而进行拷贝
    virtual AnnBaseClass* Clone() const = 0;

    //--------------------------------------------------------
    //公有 非静态 Setter
    //--------------------------------------------------------
    //前向传播
    void Forward(const vector<double>& Inputs);
protected:
    //--------------------------------------------------------
    //受保护 非静态 Getter Interface(纯虚函数)
    //--------------------------------------------------------
    //检查输入数据size是否满足要求
    virtual bool IsValidInputs(const vector<double>& Inputs) const = 0;
    //将输入，转换为自身输出的变换
    virtual vector<double> Transform() const = 0;
private:
    //--------------------------------------------------------
    //私有 非静态 数据成员
    //--------------------------------------------------------
    vector<double> m_Inputs;
    vector<double> m_Outputs;
public:
    //--------------------------------------------------------
    //公有 非静态 Getter
    //--------------------------------------------------------
    //自身Input值
    const vector<double>& Inputs  {m_Inputs};
    //自身Output值
    const vector<double>& Outputs {m_Outputs};

};

#endif /* AnnBaseClass_hpp */
