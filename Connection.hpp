//---------------------------------------------------------------------
//【文件名】 Connection.hpp
//【功能模块和目的】 定义神经元之间的连接
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------

#ifndef CONNECTION_H
#define CONNECTION_H

#include <cstddef>

class Layer;

//------------------------------------------------------------------------------
// 【类名】Connection
// 【功能】表示神经网络中神经元之间的连接关系
// 【接口说明】
//    构造函数：
//      - 通过层指针和神经元索引构造连接
//      - 通过层索引和神经元索引构造连接（带权重）
//    Getter方法：
//      - 获取源/目标神经元索引
//      - 获取源/目标层索引
//      - 获取源/目标层指针
//    Setter方法：
//      - 设置源/目标神经元索引
// 【成员变量】
//    m_source: 源层指针
//    m_sourceNeuronIdx: 源神经元索引
//    m_target: 目标层指针
//    m_targetNeuronIdx: 目标神经元索引
// 【开发者及日期】 李翔宇2025.7.25
// 【更改记录】
//------------------------------------------------------------------------------
class Connection {
public:
    Connection(Layer* source, size_t sourceNeuronIdx,
              Layer* target, size_t targetNeuronIdx);

    Connection(size_t sourceLayerIdx, size_t sourceNeuronIdx,
              size_t targetLayerIdx, size_t targetNeuronIdx,
              double weight);
    
    // 默认构造函数
    Connection() = default;  
    
    // Getter 方法
    // 获取源神经元索引
    size_t GetSourceNeuronIndex() const;
    // 获取目标神经元索引
    size_t GetTargetNeuronIndex() const;
    // 获取源层索引
    size_t GetSourceLayerIndex() const;
    // 获取目标层索引
    size_t GetTargetLayerIndexn() const;
    
    // Setter 方法
    // 设置源神经元索引
    void SetSourceNeuronIndex(size_t index);
    // 设置目标神经元索引
    void SetTargetNeuronIndex(size_t index);

    // 获取源层指针
    Layer* GetSourceLayer() const;
    // 获取目标层指针
    Layer* GetTargetLayer() const;

private:
    // 源层和目标层的指针
    Layer* m_pSource;
    // 源神经元的索引
    size_t m_SourceNeuronIdx;
    // 目标层和目标神经元的指针
    Layer* m_pTarget;
    // 目标神经元的索引
    size_t m_targetNeuronIdx;
    // 权重 
    double m_rWeight;
};
#endif // CONNECTION_H