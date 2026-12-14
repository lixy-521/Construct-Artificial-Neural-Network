//---------------------------------------------------------------------
//【文件名】 INetworkContext.hpp
//【功能模块和目的】 定义网络上下文接口，提供对网络层的访问
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------


#ifndef INETWORKCONTEXT_H
#define INETWORKCONTEXT_H

#include <cstddef> 

class Layer;

//------------------------------------------------------------------------------
// 【类名】INetworkContext
// 【功能】神经网络上下文接口类，提供对网络结构的访问接口
// 【接口说明】
//    虚析构函数（作为基类使用）
//    获取网络层数的GetLayerCount方法（noexcept保证）
//    获取指定层的GetLayer方法（常量版和非常量版）
//    获取当前层索引的GetCurrentLayerIndex方法（noexcept保证）
//    纯虚函数，派生类必须实现
//    例如：Network、NetworkProxy等类可以继承此接口类
// 【开发者及日期】 李翔宇2025.7.25
// 【更改记录】
//------------------------------------------------------------------------------
class INetworkContext {
public:
    // 获取网络中层数
    virtual size_t GetLayerCount() const noexcept = 0;
    // 获取指定层（常量版）
    virtual const Layer& GetLayer(size_t index) const = 0;
    // 获取指定层（非常量版）
    virtual Layer& GetLayer(size_t index) = 0;
    // 获取当前层索引
    virtual size_t GetCurrentLayerIndex() const noexcept = 0;
    // 设置当前层索引
    virtual ~INetworkContext() = default;
};

#endif