//---------------------------------------------------------------------
//【文件名】 Connection.cpp
//【功能模块和目的】 定义神经元之间的连接
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------

#include "Connection.hpp"
#include "Layer.hpp"

#include <cstddef>
#include <cstdint> 

//---------------------------------------------------------------------
//【函数名称】 Connection 构造函数
//【函数功能】 创建神经元之间的连接对象
//【参数】
//     - source: 输入参数，指向源层的指针
//     - sourceNeuronIdx: 输入参数，源层中神经元的索引
//     - target: 输入参数，指向目标层的指针
//     - targetNeuronIdx: 输入参数，目标层中神经元的索引
//【返回值】 无
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】
//---------------------------------------------------------------------
Connection::Connection(Layer* source, size_t sourceNeuronIdx,
                      Layer* target, size_t targetNeuronIdx)
    : m_pSource(source),
      m_SourceNeuronIdx(sourceNeuronIdx),
      m_pTarget(target),
      m_targetNeuronIdx(targetNeuronIdx){
    //空
}

//---------------------------------------------------------------------
//【函数名称】 Connection 构造函数
//【函数功能】 创建神经元之间的连接对象
//【参数】
//     - source: 输入参数，指向源层的指针
//     - sourceNeuronIdx: 输入参数，源层中神经元的索引
//     - target: 输入参数，指向目标层的指针
//     - targetNeuronIdx: 输入参数，目标层中神经元的索引
//     - weight: 输入参数，权重
//【返回值】 无
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】
//---------------------------------------------------------------------
Connection::Connection(size_t sourceLayerIdx, size_t sourceNeuronIdx,
                     size_t targetLayerIdx, size_t targetNeuronIdx,
                     double weight)
    : m_pSource(nullptr),          // 初始化为nullptr
      m_SourceNeuronIdx(sourceNeuronIdx),
      m_pTarget(nullptr),          // 初始化为nullptr
      m_targetNeuronIdx(targetNeuronIdx),
      m_rWeight(weight) {
    if (sourceLayerIdx == targetLayerIdx && 
        sourceNeuronIdx == targetNeuronIdx) {
        throw std::invalid_argument("Cannot connect neuron to itself");
    }
}

//---------------------------------------------------------------------
//【函数名称】 GetSourceNeuronIndex
//【函数功能】 获取源神经元的索引
//【参数】 无
//【返回值】 size_t 源神经元的索引值
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】
//---------------------------------------------------------------------
size_t Connection::GetSourceNeuronIndex() const {
    return m_SourceNeuronIdx;
}

//---------------------------------------------------------------------
//【函数名称】 GetTargetNeuronIndex
//【函数功能】 获取目标神经元的索引
//【参数】 无
//【返回值】 size_t 目标神经元的索引值
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】
//---------------------------------------------------------------------
size_t Connection::GetTargetNeuronIndex() const {
    return m_targetNeuronIdx;
}

//---------------------------------------------------------------------
//【函数名称】 GetSourceLayerIndex
//【函数功能】 获取源层的索引
//【参数】 无
//【返回值】 size_t 源层的索引值（若源层不存在则返回SIZE_MAX）
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】
//---------------------------------------------------------------------
size_t Connection::GetSourceLayerIndex() const {
    return m_pSource ? m_pSource->GetLayerIndex() : SIZE_MAX;
}

//---------------------------------------------------------------------
//【函数名称】 GetTargetLayerIndexn
//【函数功能】 获取目标层的索引
//【参数】 无
//【返回值】 size_t 目标层的索引值（若目标层不存在则返回SIZE_MAX）
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】
//---------------------------------------------------------------------
size_t Connection::GetTargetLayerIndexn() const {
    return m_pTarget ? m_pTarget->GetLayerIndex() : SIZE_MAX;
}

//---------------------------------------------------------------------
//【函数名称】 setSourceNeuronIndex
//【函数功能】 设置源神经元的索引
//【参数】
//     - index: 输入参数，要设置的源神经元索引值
//【返回值】 无
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】
//---------------------------------------------------------------------
void Connection::SetSourceNeuronIndex(size_t index) {
    m_SourceNeuronIdx = index;
}

//---------------------------------------------------------------------
//【函数名称】 setTargetNeuronIndex
//【函数功能】 设置目标神经元的索引
//【参数】
//     - index: 输入参数，要设置的目标神经元索引值
//【返回值】 无
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】
//---------------------------------------------------------------------
void Connection::SetTargetNeuronIndex(size_t index) {
    m_targetNeuronIdx = index;
}

//---------------------------------------------------------------------
//【函数名称】 getSourceLayer
//【函数功能】 获取源层指针
//【参数】 无
//【返回值】 Layer* 指向源层的指针（可能为nullptr）
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】
//---------------------------------------------------------------------
Layer* Connection::GetSourceLayer() const {
    return m_pSource;
}

//---------------------------------------------------------------------
//【函数名称】 getTargetLayer
//【函数功能】 获取目标层指针
//【参数】 无
//【返回值】 Layer* 指向目标层的指针（可能为nullptr）
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】
//---------------------------------------------------------------------
Layer* Connection::GetTargetLayer() const {
    return m_pTarget;
}