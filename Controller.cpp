//---------------------------------------------------------------------
//【文件名】 Cotroller.cpp
//【功能模块和目的】 控制器类实现
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------

#include "Controller.hpp"
#include "Network.hpp"
#include "Layer.hpp"
#include "TxtExporter.hpp"
#include "ANNExporter.hpp"
#include "ANNImporter.hpp"

#include <cstddef>
#include <memory>
#include <string>
#include <vector>
#include <iostream>
#include <sstream>
#include <fstream>
#include <stdexcept>
#include <algorithm> 
#include <cmath>

//---------------------------------------------------------------------
//【静态成员】 m_pControllerInstance
//【功能说明】 Controller类的单例实例指针
//【初始值】 nullptr
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------
std::shared_ptr<Controller> Controller::m_pControllerInstance{nullptr};

//---------------------------------------------------------------------
//【静态成员】 RES_STR
//【功能说明】 操作结果状态码的字符串表示数组
//【元素说明】 
//     - 0: "OK" 操作成功
//     - 1: "NETWORK_INDEX_ERROR" 网络索引错误
//     - 2: "LAYER_INDEX_ERROR" 层索引错误  
//     - 3: "IMPORT_ERROR" 导入错误
//     - 4: "EXPORT_ERROR" 导出错误
//     - 5: "UNKNOWN_ERROR" 未知错误
//     - 6: "NEURON_CONNECTION_EXISTS" 神经元连接已存在(新增)
//     - 7: "LAYERS_NOT_ADJACENT" 层不相邻(新增)
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------
const std::string Controller::RES_STR[] = {
    "OK",
    "NETWORK_INDEX_ERROR",
    "LAYER_INDEX_ERROR",
    "IMPORT_ERROR",
    "EXPORT_ERROR",
    "UNKNOWN_ERROR",
    "NEURON_CONNECTION_EXISTS", // 新增
    "LAYERS_NOT_ADJACENT"       // 新增

};

//---------------------------------------------------------------------
//【函数名称】 GetInstance
//【函数功能】 获取控制器单例实例
//【参数】 无
//【返回值】 std::shared_ptr<Controller> 控制器共享指针
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------
std::shared_ptr<Controller> Controller::GetInstance(){
    if (!m_pControllerInstance){
        m_pControllerInstance = std::shared_ptr<Controller>(new Controller());
    }
    return m_pControllerInstance;
}

//---------------------------------------------------------------------
//【函数名称】 CreateAndSetToCurrent
//【函数功能】 创建新网络并设为当前网络
//【参数】 
//     - network_id: 输入参数，新网络的标识名称
//【返回值】 Controller::RES 操作结果状态码
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------
Controller::RES Controller::CreateAndSetToCurrent(const std::string& network_id){
    m_Networks.push_back(std::make_shared<Network>(network_id));
    m_CurrentNetworkIndex = m_Networks.size() - 1;
    return RES::OK;
}

//---------------------------------------------------------------------
//【函数名称】 SelectCurrentNetwork
//【函数功能】 设置指定索引的网络为当前网络
//【参数】 
//     - networkIndex: 输入参数，网络索引值
//【返回值】 Controller::RES 操作结果状态码
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------
Controller::RES Controller::SelectCurrentNetwork(size_t networkIndex){
    if (networkIndex >= m_Networks.size()){
        return RES::NETWORK_INDEX_ERROR;
    }
    m_CurrentNetworkIndex = networkIndex;
    return RES::OK;
}

//---------------------------------------------------------------------
//【函数名称】 RemoveNetwork
//【函数功能】 删除指定索引的网络
//【参数】 
//     - networkIndex: 输入参数，要删除的网络索引值
//【返回值】 Controller::RES 操作结果状态码
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------
Controller::RES Controller::RemoveNetwork(size_t networkIndex){
    if (networkIndex >= m_Networks.size()){
        return RES::NETWORK_INDEX_ERROR;
    }
    m_Networks.erase(m_Networks.begin() + networkIndex);
    if (m_Networks.empty()){
        m_CurrentNetworkIndex = SIZE_MAX;
    }
    else if (networkIndex == m_CurrentNetworkIndex){
        m_CurrentNetworkIndex = 0;
    }
    return RES::OK;
}

//---------------------------------------------------------------------
//【函数名称】 ExportNetwork
//【函数功能】 导出指定网络到文件
//【参数】 
//     - fileName: 输入参数，目标文件名
//     - networkIndex: 输入参数，要导出的网络索引值
//【返回值】 Controller::RES 操作结果状态码
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------
Controller::RES Controller::ExportNetwork(const std::string& fileName, size_t networkIndex){
    if (networkIndex >= m_Networks.size()){
        return RES::NETWORK_INDEX_ERROR;
    }
    try{
        ANNExporter::ExportToFile(fileName, *m_Networks[networkIndex]);
    }
    catch (...){
        return RES::EXPORT_ERROR;
    }
    return RES::OK;
}

//---------------------------------------------------------------------
//【函数名称】 ImportNetwork
//【函数功能】 从文件导入网络配置
//【参数】 
//     - fileName: 输入参数，源文件名
//     - networkIndex: 输入参数，要导入的网络索引值
//【返回值】 Controller::RES 操作结果状态码
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 2025.8.1 重构使用ANNImporter
//---------------------------------------------------------------------
Controller::RES Controller::ImportNetwork(const std::string& fileName, size_t networkIndex) {
    // 检查并创建网络（如果需要）
    if (m_Networks.empty() || networkIndex >= m_Networks.size()) {
        m_Networks.push_back(std::make_shared<Network>("ImportedNetwork"));
        networkIndex = m_Networks.size() - 1;
    }

    // 检查文件是否存在
    std::ifstream testFile(fileName);
    if (!testFile.good()) {
        return RES::IMPORT_ERROR;
    }
    testFile.close();

    try {
        ANNImporter importer;
        auto& network = *m_Networks[networkIndex];
        auto result = importer.ImportFromFile(fileName, network);
        
        if (result == ImportResult::OK) {
            return RES::OK;
        } else {
            return RES::IMPORT_ERROR;
        }
    } 
    catch (const std::exception& e) {
        return RES::IMPORT_ERROR;
    }
}

//---------------------------------------------------------------------
//【函数名称】 ImportCurrentNetwork
//【函数功能】 导入文件到当前网络
//【参数】 
//     - fileName: 输入参数，要导入的文件路径
//【返回值】 Controller::RES 操作结果状态码
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------
Controller::RES Controller::ImportCurrentNetwork(const std::string& fileName){
    return ImportNetwork(fileName, m_CurrentNetworkIndex);
}

//---------------------------------------------------------------------
//【函数名称】 ExportCurrentNetwork
//【函数功能】 导出当前网络到文件
//【参数】 
//     - fileName: 输入参数，目标文件路径
//【返回值】 Controller::RES 操作结果状态码
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------
Controller::RES Controller::ExportCurrentNetwork(const std::string& fileName){
    return ExportNetwork(fileName, m_CurrentNetworkIndex);
}

//---------------------------------------------------------------------
//【函数名称】 AppendLayerToNetwork
//【函数功能】 向指定网络追加层
//【参数】 
//     - networkIndex: 输入参数，目标网络索引
//     - layer: 输入参数，要添加的层对象（右值引用）
//【返回值】 Controller::RES 操作结果状态码
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------
Controller::RES Controller::AppendLayerToNetwork(size_t networkIndex, Layer&& layer){
    if (networkIndex >= m_Networks.size()){
        return RES::NETWORK_INDEX_ERROR;
    }
    m_Networks[networkIndex]->AddLayer(std::make_unique<Layer>(std::move(layer)));
    return RES::OK;
}

//---------------------------------------------------------------------
//【函数名称】 AppendLayerToCurrentNetwork
//【函数功能】 向当前网络追加层
//【参数】 
//     - layer: 输入参数，要添加的层对象（右值引用）
//【返回值】 Controller::RES 操作结果状态码
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------
Controller::RES Controller::AppendLayerToCurrentNetwork(Layer&& layer){
    return AppendLayerToNetwork(m_CurrentNetworkIndex, std::move(layer));
}

//---------------------------------------------------------------------
//【函数名称】 RemoveLayerFromNetwork
//【函数功能】 从指定网络移除层
//【参数】 
//     - networkIndex: 输入参数，目标网络索引
//     - layerIndex: 输入参数，要移除的层索引
//【返回值】 Controller::RES 操作结果状态码
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------
Controller::RES Controller::RemoveLayerFromNetwork(size_t networkIndex, size_t layerIndex){
    if (networkIndex >= m_Networks.size()){
        return RES::NETWORK_INDEX_ERROR;
    }
    auto& net = *m_Networks[networkIndex];
    if (layerIndex >= net.GetLayerSize()){
        return RES::LAYER_INDEX_ERROR;
    }
    try{
        net.RemoveLayer(layerIndex);
    }
    catch (...){
        return RES::LAYER_INDEX_ERROR;
    }
    return RES::OK;
}

//---------------------------------------------------------------------
//【函数名称】 RemoveLayerFromCurrentNetwork
//【函数功能】 从当前网络移除层
//【参数】 
//     - layerIndex: 输入参数，要移除的层索引
//【返回值】 Controller::RES 操作结果状态码
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------
Controller::RES Controller::RemoveLayerFromCurrentNetwork(size_t layerIndex){
    return RemoveLayerFromNetwork(m_CurrentNetworkIndex, layerIndex);
}

//---------------------------------------------------------------------
//【函数名称】 ListNetworks
//【函数功能】 获取所有网络信息列表
//【参数】 
//     - infoList: 输出参数，存储网络信息的列表
//【返回值】 Controller::RES 操作结果状态码
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------
Controller::RES Controller::ListNetworks(NetworkInfoList& infoList){
    infoList.clear();
    for (const auto& net : m_Networks){
        NetworkInfo info;
        info.Name = net->GetID();
        info.LayerCount = net->GetLayerSize();
        info.NeuronCount = 0;

        // 计算总神经元数量
        for (size_t i = 0; i < net->GetLayerSize(); ++i){
            info.NeuronCount += net->operator[](i).GetNeuronSize();
        }

        infoList.push_back(info);
    }
    return RES::OK;
}

//---------------------------------------------------------------------
//【函数名称】 GetNetwork
//【函数功能】 获取指定索引的网络对象
//【参数】 
//     - index: 输入参数，网络索引
//【返回值】 std::shared_ptr<Network> 网络共享指针（可能为nullptr）
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------
std::shared_ptr<Network> Controller::GetNetwork(size_t index) const{
    if (index < m_Networks.size()){
        return m_Networks[index]; // 正确返回shared_ptr<Network>
    }
    return nullptr; // 返回空指针
}

//---------------------------------------------------------------------
//【函数名称】 ListNetwork
//【函数功能】 获取指定网络详细信息
//【参数】 
//     - networkIndex: 输入参数，网络索引
//     - info: 输出参数，存储网络信息的结构体
//【返回值】 Controller::RES 操作结果状态码
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------
Controller::RES Controller::ListNetwork(size_t networkIndex, NetworkInfo& info){
    if (networkIndex >= m_Networks.size()){
        return RES::NETWORK_INDEX_ERROR;
    }
    auto& net = *m_Networks[networkIndex];
    info.Name = net.GetID();
    info.LayerCount = net.GetLayerSize();
    info.NeuronCount = 0;
    for (size_t i = 0; i < net.GetLayerSize(); ++i){
        info.NeuronCount += net[i].GetNeuronSize();
    }
    return RES::OK;
}

//---------------------------------------------------------------------
//【函数名称】 ListCurrentNetwork
//【函数功能】 获取当前网络详细信息
//【参数】 
//     - info: 输出参数，存储网络信息的结构体
//【返回值】 Controller::RES 操作结果状态码
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------
Controller::RES Controller::ListCurrentNetwork(NetworkInfo& info){
    return ListNetwork(m_CurrentNetworkIndex, info);
}

//---------------------------------------------------------------------
//【函数名称】 SetNeuronBias
//【函数功能】 设置指定神经元的偏置值
//【参数】 
//     - networkIndex: 输入参数，网络索引
//     - layerIndex: 输入参数，层索引
//     - neuronIndex: 输入参数，神经元索引
//     - bias: 输入参数，要设置的偏置值
//【返回值】 Controller::RES 操作结果状态码
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------
Controller::RES Controller::SetNeuronBias(size_t networkIndex, size_t layerIndex, size_t neuronIndex, double bias){
    // 检查网络索引是否有效
    if (networkIndex >= m_Networks.size()){
        return RES::NETWORK_INDEX_ERROR;
    }

    auto& network = *m_Networks[networkIndex];

    // 检查层索引是否有效
    if (layerIndex >= network.GetLayerSize()){
        return RES::LAYER_INDEX_ERROR;
    }

    auto& layer = network[layerIndex];

    // 检查神经元索引是否有效
    if (neuronIndex >= layer.GetNeuronSize()){
        return RES::LAYER_INDEX_ERROR;
    }

    // 获取目标神经元并设置偏置
    auto& neuron = layer.GetNeuron(neuronIndex);
    neuron.SetBias(bias);

    return RES::OK;
}

//---------------------------------------------------------------------
//【函数名称】 RemoveNeuronFromNetwork
//【函数功能】 从指定网络移除神经元
//【参数】 
//     - networkIndex: 输入参数，网络索引
//     - layerIndex: 输入参数，层索引
//     - neuronIndex: 输入参数，神经元索引
//【返回值】 Controller::RES 操作结果状态码
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------
Controller::RES Controller::RemoveNeuronFromNetwork(size_t networkIndex, size_t layerIndex, size_t neuronIndex){
    if (networkIndex >= m_Networks.size()){
        return RES::NETWORK_INDEX_ERROR;
    }
    auto& network = *m_Networks[networkIndex];
    if (layerIndex >= network.GetLayerSize()){
        return RES::LAYER_INDEX_ERROR;
    }
    auto& layer = network[layerIndex];
    if (neuronIndex >= layer.GetNeuronSize()){
        return RES::LAYER_INDEX_ERROR;
    }

    try{
        auto& network = *m_Networks[networkIndex];
        auto& layer = network[layerIndex];

        // 定义回调函数：处理连接的删除
        auto removeConnections = [&network](size_t from_layer, size_t from_neuron,
                                            size_t to_layer, size_t to_neuron){
            // 删除源神经元的输出连接
            if (from_layer < network.GetLayerSize()){
                network[from_layer].GetNeuron(from_neuron).Remove_outgoing_connection(to_layer, to_neuron);
            }
            // 删除目标神经元的输入连接
            if (to_layer < network.GetLayerSize()){
                network[to_layer].GetNeuron(to_neuron).Remove_incoming_connection(from_layer, from_neuron);
            }
        };

        // 调用时传递两个回调函数（此处用同一个函数处理双向连接）
        layer.RemoveNeuron(
            neuronIndex,       // 要删除的神经元索引
            removeConnections, // 处理输入连接的回调
            removeConnections  // 处理输出连接的回调
        );
        return RES::OK;
    }
    catch (...){
        return RES::UNKNOWN_ERROR;
    }
}

//---------------------------------------------------------------------
//【函数名称】 RemoveNeuronFromCurrentNetwork
//【函数功能】 从当前网络移除神经元
//【参数】 
//     - layerIndex: 输入参数，层索引
//     - neuronIndex: 输入参数，神经元索引
//【返回值】 Controller::RES 操作结果状态码
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------
Controller::RES Controller::RemoveNeuronFromCurrentNetwork(size_t layerIndex, size_t neuronIndex){
    return RemoveNeuronFromNetwork(m_CurrentNetworkIndex, layerIndex, neuronIndex);
}

//---------------------------------------------------------------------
//【函数名称】 ConnectNeurons
//【函数功能】 连接两个神经元
//【参数】 
//     - networkIndex: 输入参数，网络索引
//     - fromLayerIndex: 输入参数，源层索引
//     - fromNeuronIndex: 输入参数，源神经元索引
//     - toLayerIndex: 输入参数，目标层索引
//     - toNeuronIndex: 输入参数，目标神经元索引
//     - weight: 输入参数，连接权重
//【返回值】 Controller::RES 操作结果状态码
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------
Controller::RES Controller::ConnectNeurons(size_t networkIndex,
                                           size_t fromLayerIndex, size_t fromNeuronIndex,
                                           size_t toLayerIndex, size_t toNeuronIndex,
                                           double weight){
    // 检查网络索引
    if (networkIndex >= m_Networks.size()){
        return RES::NETWORK_INDEX_ERROR;
    }

    auto& network = *m_Networks[networkIndex];

    // 检查层索引
    if (fromLayerIndex >= network.GetLayerSize() || toLayerIndex >= network.GetLayerSize()){
        return RES::LAYER_INDEX_ERROR;
    }

    // 检查神经元索引
    auto& fromLayer = network[fromLayerIndex];
    auto& toLayer = network[toLayerIndex];
    if (fromNeuronIndex >= fromLayer.GetNeuronSize() || toNeuronIndex >= toLayer.GetNeuronSize()){
        return RES::LAYER_INDEX_ERROR;
    }

    // 检查层是否相邻
    if (abs(static_cast<int>(fromLayerIndex) - static_cast<int>(toLayerIndex)) != 1){
        return RES::LAYER_INDEX_ERROR;
    }

    // 检查是否已有连接
    auto& fromNeuron = fromLayer.GetNeuron(fromNeuronIndex);
    if (fromNeuron.HasConnectionTo(toLayerIndex, toNeuronIndex)){
        return RES::LAYER_INDEX_ERROR; // 或者可以定义一个新的错误类型
    }

    // 建立连接
    try{
        fromLayer.ConnectNeurons(fromNeuronIndex, toLayerIndex, toNeuronIndex, weight);
        return RES::OK;
    }
    catch (...){
        return RES::UNKNOWN_ERROR;
    }
}

//---------------------------------------------------------------------
//【函数名称】 ConnectNeuronsInCurrentNetwork
//【函数功能】 在当前网络连接两个神经元
//【参数】 
//     - fromLayerIndex: 输入参数，源层索引
//     - fromNeuronIndex: 输入参数，源神经元索引
//     - toLayerIndex: 输入参数，目标层索引
//     - toNeuronIndex: 输入参数，目标神经元索引
//     - weight: 输入参数，连接权重
//【返回值】 Controller::RES 操作结果状态码
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------
Controller::RES Controller::ConnectNeuronsInCurrentNetwork(size_t fromLayerIndex, size_t fromNeuronIndex,
                                                           size_t toLayerIndex, size_t toNeuronIndex,
                                                           double weight){
    return ConnectNeurons(m_CurrentNetworkIndex,
                          fromLayerIndex, fromNeuronIndex,
                          toLayerIndex, toNeuronIndex,
                          weight);
}

//---------------------------------------------------------------------
//【函数名称】 GetNetworkStatistics
//【函数功能】 获取指定网络统计信息
//【参数】 
//     - networkIndex: 输入参数，网络索引
//     - stats: 输出参数，存储统计信息的结构体
//【返回值】 Controller::RES 操作结果状态码
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------
Controller::RES Controller::GetNetworkStatistics(size_t networkIndex, NetworkStatistics& stats) const{
    if (networkIndex >= m_Networks.size()){
        return RES::NETWORK_INDEX_ERROR;
    }

    auto& network = *m_Networks[networkIndex];
    stats.totalLayers = network.GetLayerSize();
    stats.totalNeurons = 0;
    stats.totalSynapses = 0;

    // 遍历所有层和神经元
    for (size_t l = 0; l < network.GetLayerSize(); ++l){
        auto& layer = network[l];
        stats.totalNeurons += layer.GetNeuronSize();

        // 统计每个神经元的连接数
        for (size_t n = 0; n < layer.GetNeuronSize(); ++n){
            auto& neuron = layer.GetNeuron(n);
            stats.totalSynapses += neuron.Total_GetConnectionCount();
        }
    }

    return RES::OK;
}

//---------------------------------------------------------------------
//【函数名称】 GetCurrentNetworkStatistics
//【函数功能】 获取当前网络统计信息
//【参数】 
//     - stats: 输出参数，存储统计信息的结构体
//【返回值】 Controller::RES 操作结果状态码
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------
Controller::RES Controller::GetCurrentNetworkStatistics(NetworkStatistics& stats) const{
    return GetNetworkStatistics(m_CurrentNetworkIndex, stats);
}

//---------------------------------------------------------------------
//【函数名称】 ValidateNetwork
//【函数功能】 验证指定网络的有效性
//【参数】 
//     - networkIndex: 输入参数，网络索引
//     - isValid: 输出参数，验证结果
//【返回值】 Controller::RES 操作结果状态码
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------
Controller::RES Controller::ValidateNetwork(size_t networkIndex, bool& isValid) const{
    if (networkIndex >= m_Networks.size()){
        return RES::NETWORK_INDEX_ERROR;
    }

    isValid = m_Networks[networkIndex]->IsValid();
    return RES::OK;
}

//---------------------------------------------------------------------
//【函数名称】 ValidateCurrentNetwork
//【函数功能】 验证当前网络的有效性
//【参数】 
//     - isValid: 输出参数，验证结果
//【返回值】 Controller::RES 操作结果状态码
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------
Controller::RES Controller::ValidateCurrentNetwork(bool& isValid) const{
    return ValidateNetwork(m_CurrentNetworkIndex, isValid);
}

//---------------------------------------------------------------------
//【函数名称】 SetNeuronActivation
//【函数功能】 设置神经元的激活函数类型
//【参数】 
//     - networkIndex: 输入参数，网络索引
//     - layerIndex: 输入参数，层索引
//     - neuronIndex: 输入参数，神经元索引
//     - type: 输入参数，激活函数类型枚举
//【返回值】 Controller::RES 操作结果状态码
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------
Controller::RES Controller::SetNeuronActivation(size_t networkIndex, 
                                              size_t layerIndex,
                                              size_t neuronIndex,
                                              ActivationType type) {
    if (networkIndex >= m_Networks.size()) {
        return RES::NETWORK_INDEX_ERROR;
    }

    auto& network = *m_Networks[networkIndex];
    if (layerIndex >= network.GetLayerSize()) {
        return RES::LAYER_INDEX_ERROR;
    }

    auto& layer = network[layerIndex];
    if (neuronIndex >= layer.GetNeuronSize()) {
        return RES::LAYER_INDEX_ERROR;
    }

    auto& neuron = m_Networks[networkIndex]->operator[](layerIndex).GetNeuron(neuronIndex);
    switch (type) {
        case ActivationType::LINEAR:
            neuron.SetActivationFunction(std::make_unique<LinearActivation>());
            break;
        case ActivationType::SIGMOID:
            neuron.SetActivationFunction(std::make_unique<SigmoidActivation>());
            break;
        case ActivationType::TANH:
            neuron.SetActivationFunction(std::make_unique<TanhActivation>());
            break;
        case ActivationType::RELU:
            neuron.SetActivationFunction(std::make_unique<ReLUActivation>());
            break;
        default:
            return RES::UNKNOWN_ERROR;
    }

    return RES::OK;
}

//---------------------------------------------------------------------
//【函数名称】 InsertLayerAt
//【函数功能】 在指定位置插入层
//【参数】 
//     - networkIndex: 输入参数，网络索引
//     - position: 输入参数，插入位置
//     - layer: 输入参数，要插入的层对象（右值引用）
//【返回值】 Controller::RES 操作结果状态码
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------
Controller::RES Controller::InsertLayerAt(size_t networkIndex, size_t position, 
                                        Layer&& layer, LayerInsertMode mode) {
    if (networkIndex >= m_Networks.size()) {
        return RES::NETWORK_INDEX_ERROR;
    }
    
    auto& network = *m_Networks[networkIndex];
    if (position > network.GetLayerSize()) {
        return RES::LAYER_INDEX_ERROR;
    }
    
    try {
        // 1. 插入新层
        network.InsertLayer(position, std::make_unique<Layer>(std::move(layer)));
        
        if (mode == LayerInsertMode::REPLACE_CONNECTIONS) {
            // 原有逻辑：断开与前后层的连接
            if (position > 0) {
                Layer& prevLayer = network[position-1];
                for (size_t i = 0; i < prevLayer.GetNeuronSize(); ++i) {
                    prevLayer.GetNeuron(i).Clear_outgoing_connections();
                }
            }
            
            if (position + 1 < network.GetLayerSize()) {
                Layer& nextLayer = network[position+1];
                for (size_t i = 0; i < nextLayer.GetNeuronSize(); ++i) {
                    nextLayer.GetNeuron(i).Clear_incoming_connections();
                }
                nextLayer.SetInputSize(network[position].GetNeuronSize());
            }
        } else {
            // 新模式：保持原有连接
            if (position > 0 && position < network.GetLayerSize() - 1) {
                // 将前一层的输出连接转移到新层
                Layer& prevLayer = network[position-1];
                Layer& newLayer = network[position];
                Layer& nextLayer = network[position+1];
                
                // 设置新层的输入大小
                newLayer.SetInputSize(prevLayer.GetNeuronSize());
                
                // 重建连接
                for (size_t i = 0; i < prevLayer.GetNeuronSize(); ++i) {
                    auto& prevNeuron = prevLayer.GetNeuron(i);
                    auto outgoing = prevNeuron.GetOutgoingConnections();
                    
                    // 重新连接前一层的神经元到新层
                    for (size_t j = 0; j < newLayer.GetNeuronSize(); ++j) {
                        // 这里可以设置默认权重或使用某种分配策略
                        double weight = 1.0; // 默认权重
                        prevLayer.ConnectNeurons(i, position, j, weight);
                    }
                    
                    // 重新连接新层的神经元到后一层
                    for (const auto& conn : outgoing) {
                        size_t toLayer = std::get<0>(conn);
                        size_t toNeuron = std::get<1>(conn);
                        double weight = std::get<2>(conn);
                        
                        // 因为插入新层，原toLayer索引需要+1
                        newLayer.ConnectNeurons(0, toLayer+1, toNeuron, weight);
                    }
                }
            }
        }
        
        return RES::OK;
    } catch (...) {
        return RES::UNKNOWN_ERROR;
    }
}

//---------------------------------------------------------------------
//【函数名称】 InsertNeuronAt
//【函数功能】 在指定位置插入神经元
//【参数】 
//     - networkIndex: 输入参数，网络索引
//     - layerIndex: 输入参数，层索引
//     - position: 输入参数，插入位置
//     - neuron: 输入参数，要插入的神经元对象（右值引用）
//【返回值】 Controller::RES 操作结果状态码
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------
Controller::RES Controller::InsertNeuronAt(size_t networkIndex, size_t layerIndex, 
                                         size_t position, Neuron&& neuron) {
    if (networkIndex >= m_Networks.size()) {
        return RES::NETWORK_INDEX_ERROR;
    }
    
    auto& network = *m_Networks[networkIndex];
    if (layerIndex >= network.GetLayerSize()) {
        return RES::LAYER_INDEX_ERROR;
    }
    
    auto& layer = network[layerIndex];
    if (position > layer.GetNeuronSize()) {
        return RES::LAYER_INDEX_ERROR;
    }

    try {
        // 预处理神经元配置
        if (layerIndex == 0) {
            // 输入层特殊处理
            neuron.ClearDendrites();
            neuron.AddDendrite(1.0);
            neuron.SetHasExternalInput(true);
        } else {
            // 非输入层：树突数量等于前一层的神经元数量
            size_t prevLayerSize = network[layerIndex - 1].GetNeuronSize();
            neuron.ClearDendrites();
            for (size_t i = 0; i < prevLayerSize; ++i) {
                neuron.AddDendrite(1.0); // 初始化默认权重
            }
        }
        // 设置激活函数（已在调用前设置）
        // 执行插入
        layer.InsertNeuron(position, std::move(neuron));
        return RES::OK;
    } catch (const std::exception& e) {
        std::cerr << "插入神经元失败: " << e.what() << std::endl;
        return RES::UNKNOWN_ERROR;
    }
}

//---------------------------------------------------------------------
//【函数名称】 InsertNeuronAtCurrent
//【函数功能】 在当前网络指定位置插入神经元
//【参数】 
//     - layerIndex: 输入参数，层索引
//     - position: 输入参数，插入位置
//     - neuron: 输入参数，要插入的神经元对象（右值引用）
//【返回值】 Controller::RES 操作结果状态码
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------
Controller::RES Controller::InsertNeuronAtCurrent(size_t layerIndex, size_t position, Neuron&& neuron){
    return InsertNeuronAt(m_CurrentNetworkIndex, layerIndex, position, std::move(neuron));
}
