//---------------------------------------------------------------------
//【文件名】 Controller.hpp
//【功能模块和目的】 控制器类实现
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------

#ifndef Controller_HPP
#define Controller_HPP

#include <string>
#include <vector>
#include <memory>
#include "Network.hpp"
#include "Layer.hpp"

//-----------------------------------------------------------------------------
// 【类名】Controller
// 【功能】神经网络控制器，负责管理神经网络的生命周期和操作
// 【接口说明】
//      1. 网络管理接口：CreateNetwork(), SelectNetwork(), DeleteNetwork(),
//      ImportNetwork(), ExportNetwork()
//      2. 层管理接口：AddLayer(), RemoveLayer(), InsertLayer()
//      3. 神经元管理接口：AddNeuron(), RemoveNeuron(), ConnectNeurons()
//      4. 查询接口：GetNetworkInfo(), GetNetworkStatistics()
//      5. 枚举类型：RES（操作结果状态码）, ActivationType（激活函数类型）
//      6. 嵌套类：NetworkInfo（网络基本信息）, NetworkStatistics（网络统计信息）
// 【开发者及日期】李翔宇 2025.7.25
// 【更改记录】
//-----------------------------------------------------------------------------
class Controller{
public:
    //-----------------------------------------------------------------------------
    // 【类名】RES
    // 【功能】神经网络操作结果状态码枚举类
    // 【枚举说明】
    // 1. OK = 0: 操作成功
    // 2. NETWORK_INDEX_ERROR = 1: 网络索引错误
    // 3. LAYER_INDEX_ERROR = 2: 层索引错误
    // 4. IMPORT_ERROR = 3: 导入错误
    // 5. EXPORT_ERROR = 4: 导出错误
    // 6. UNKNOWN_ERROR = 5: 未知错误
    // 7. NEURON_CONNECTION_EXISTS = 6: 神经元连接已存在(新增)
    // 8. LAYERS_NOT_ADJACENT = 7: 层不相邻(新增)
    // 【开发者及日期】李翔宇 2025.7.25
    // 【更改记录】
    //-----------------------------------------------------------------------------
    enum class RES : int{
        OK = 0,
        NETWORK_INDEX_ERROR = 1,
        LAYER_INDEX_ERROR = 2,
        IMPORT_ERROR = 3,
        EXPORT_ERROR = 4,
        UNKNOWN_ERROR = 5,
        NEURON_CONNECTION_EXISTS = 6, 
        LAYERS_NOT_ADJACENT = 7,   
    };

    //-----------------------------------------------------------------------------
    // 【类名】ActivationType
    // 【功能】神经网络激活函数类型枚举类
    // 【枚举说明】
    //      1. LINEAR = 0: 线性激活函数(f(x)=x)
    //      2. SIGMOID = 1: Sigmoid激活函数(f(x)=1/(1+e^-x))
    //      3. TANH = 2: 双曲正切激活函数(f(x)=tanh(x))
    //      4. RELU = 3: 修正线性单元激活函数(f(x)=max(0,x))
    // 【开发者及日期】李翔宇 2025.7.25
    // 【更改记录】
    //-----------------------------------------------------------------------------
    enum class ActivationType{
        LINEAR = 0, 
        SIGMOID = 1,
        TANH = 2,
        RELU = 3
    };

    //-----------------------------------------------------------------------------
    // 【类名】NetworkInfo
    // 【功能】神经网络基本信息结构体
    // 【成员说明】
    //      1. Name: 网络名称(std::string)
    //      2. LayerCount: 网络层数(size_t)
    //      3. NeuronCount: 神经元总数(size_t)
    // 【开发者及日期】李翔宇 2025.7.25
    // 【更改记录】
    //-----------------------------------------------------------------------------
    class NetworkInfo{
    public:
        std::string Name;
        size_t LayerCount;
        size_t NeuronCount;
    };

    using NetworkInfoList = std::vector<NetworkInfo>;

    //结构体 NetworkStatistics 统计神经网络信息
    struct NetworkStatistics{
        size_t totalLayers;
        size_t totalNeurons;
        size_t totalSynapses;
    };
    
    //-----------------------------------------------------------------------------
    // 【类名】 LayerInsertMode
    // 【功能】 连接模式
    // 【成员说明】
    //        1. REPLACE_CONNECTIONS 断开连接
    //        2. PRESERVE_CONNECTIONS 保持原有连接
    // 【开发者及日期】李翔宇 2025.7.26
    // 【更改记录】 暂时废弃
    //-----------------------------------------------------------------------------
    enum class LayerInsertMode {
        REPLACE_CONNECTIONS,  // 默认模式，会断开相邻层连接
        PRESERVE_CONNECTIONS  // 新模式，保持原有连接
    };

    //--------------------------------------------------------------------------
    // 单例模式相关
    //--------------------------------------------------------------------------
    // 禁止拷贝构造和赋值
    Controller(const Controller& ) = delete;
    // 禁止移动构造和赋值
    Controller& operator=(const Controller& ) = delete;
    // 析构函数
    virtual ~Controller() = default;
    // 获取控制器实例
    static std::shared_ptr<Controller> GetInstance();

    //--------------------------------------------------------------------------
    // 网络管理相关
    //--------------------------------------------------------------------------
    // 创建空网络并设为当前网络
    RES CreateAndSetToCurrent(const std::string& network_id = "");
    // 设置指定网络为当前网络
    RES SelectCurrentNetwork(size_t networkIndex);
    // 删除指定网络
    RES RemoveNetwork(size_t networkIndex);
    // 导入指定文件到指定网络
    RES ImportNetwork(const std::string& fileName, size_t networkIndex);
    // 导出指定网络到指定文件
    RES ExportNetwork(const std::string& fileName, size_t networkIndex);
    // 导入指定文件到当前网络
    RES ImportCurrentNetwork(const std::string& fileName);
    // 导出当前网络到指定文件
    RES ExportCurrentNetwork(const std::string& fileName);

    //--------------------------------------------------------------------------
    // 层管理相关
    //--------------------------------------------------------------------------
    // 向指定网络添加层
    RES AppendLayerToNetwork(size_t networkIndex, Layer&& layer);
    // 向当前网络添加层
    RES AppendLayerToCurrentNetwork(Layer&& layer);
    // 移除指定网络中的指定层
    RES RemoveLayerFromNetwork(size_t networkIndex, size_t layerIndex);
    // 移除当前网络中的指定层
    RES RemoveLayerFromCurrentNetwork(size_t layerIndex);
    // 移除神经元
    RES RemoveNeuronFromNetwork(size_t networkIndex, size_t layerIndex, size_t neuronIndex);
    // 移除当前网络中的神经元
    RES RemoveNeuronFromCurrentNetwork(size_t layerIndex, size_t neuronIndex);
    // 向指定网络插入层
    RES ConnectNeurons(size_t networkIndex,
                       size_t fromLayerIndex, size_t fromNeuronIndex,
                       size_t toLayerIndex, size_t toNeuronIndex,
                       double weight = 1.0);
    // 向当前网络插入层
    RES ConnectNeuronsInCurrentNetwork(size_t fromLayerIndex, size_t fromNeuronIndex,
                                       size_t toLayerIndex, size_t toNeuronIndex,
                                       double weight = 1.0);
    // 向指定网络插入层
    RES SetNeuronActivation(size_t networkIndex, size_t layerIndex,
                            size_t neuronIndex, ActivationType type);
    // 向当前网络插入层
    RES InsertLayerAt(size_t networkIndex, size_t position, Layer&& layer, 
                 LayerInsertMode mode = LayerInsertMode::REPLACE_CONNECTIONS);
    // 向指定网络插入层
    RES InsertNeuronAt(size_t networkIndex, size_t layerIndex, size_t position, Neuron&& neuron);
    // 向当前网络插入层
    RES InsertNeuronAtCurrent(size_t layerIndex, size_t position, Neuron&& neuron);
    // 设置神经元偏置
    RES SetNeuronBias(size_t networkIndex, size_t layerIndex, size_t neuronIndex, double bias);


    //--------------------------------------------------------------------------
    // 查询相关
    //--------------------------------------------------------------------------
    // 列出所有网络信息
    RES ListNetworks(NetworkInfoList& infoList);
    // 列出指定网络信息
    RES ListNetwork(size_t networkIndex, NetworkInfo& info);
    // 列出当前网络信息
    RES ListCurrentNetwork(NetworkInfo& info);
    // 获取指定网络的统计信息
    RES GetNetworkStatistics(size_t networkIndex, NetworkStatistics& stats) const;
    // 获取当前网络的统计信息
    RES GetCurrentNetworkStatistics(NetworkStatistics& stats) const;
    // 获取指定网络的层数量
    RES ValidateNetwork(size_t networkIndex, bool& isValid) const;
    // 获取当前网络的层数量
    RES ValidateCurrentNetwork(bool& isValid) const;

    //--------------------------------------------------------------------------
    // 获取网络列表
    //--------------------------------------------------------------------------
    std::shared_ptr<Network> GetNetwork(size_t index) const;   

    //--------------------------------------------------------------------------
    // 只读数据成员
    //--------------------------------------------------------------------------
    const size_t& CurrentNetworkIndex{m_CurrentNetworkIndex};

    //--------------------------------------------------------------------------
    // 静态数据成员
    //--------------------------------------------------------------------------
    static const std::string RES_STR[];
    

private:
    // 私有构造函数
    Controller() = default;
    // 当前网络索引
    size_t m_CurrentNetworkIndex{SIZE_MAX};
    // 所有网络实例指针列表
    std::vector<std::shared_ptr<Network>> m_Networks{};
    // 控制器实例指针
    static std::shared_ptr<Controller> m_pControllerInstance;
};

#endif 