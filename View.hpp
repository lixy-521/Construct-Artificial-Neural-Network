//---------------------------------------------------------------------
//【文件名】 View.hpp
//【功能模块和目的】 实现视图类
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------

#ifndef VIEW_NN_HPP
#define VIEW_NN_HPP

#include "Controller.hpp"

#include <string>
#include <memory>


//---------------------------------------------------------------------
//【类名】 View
//【功能】 神经网络管理系统的用户界面类，负责所有菜单显示和用户交互
//【接口说明】
//    公共接口：
//      - MainMenu(): 显示主菜单并获取用户选择
//    私有菜单方法（按功能分组）：
//      网络管理：
//        - List/Create/Import/Export/Select网络相关菜单
//      网络修改：
//        - 层/神经元/连接管理的各类菜单
//      统计与推理：
//        - 统计/验证/推理功能菜单
//【开发者及日期】 李翔宇 2025.7.25
//【更改记录】
//---------------------------------------------------------------------
class View {
public:
    // 构造函数，初始化视图组件
    View();
    // 显示主菜单并返回用户选择
    std::string MainMenu() const;

    // 禁止拷贝构造
    View(const View&) = delete;
    // 禁止拷贝赋值
    View& operator=(const View&) = delete;
    
private:
    // 网络管理功能
    // 显示网络列表菜单
    std::string ListNetworksMenu() const; 
    // 显示创建网络菜单
    std::string CreateNetworkMenu() const; 
    // 显示导入网络菜单
    std::string ImportNetworkMenu() const; 
    // 显示导出网络菜单
    std::string ExportNetworkMenu() const; 
    // 显示选择网络菜单
    std::string SelectNetworkMenu() const; 
    
    // 网络修改功能
    // 显示层列表菜单
    std::string ListLayersMenu() const; 
    // 显示添加层菜单
    std::string AddLayerMenu() const; 
    // 显示移除层菜单
    std::string RemoveLayerMenu() const; 
    // 显示神经元列表菜单
    std::string ListNeuronsMenu() const; 
    // 显示修改神经元菜单
    std::string ModifyNeuronMenu() const; 
    // 显示神经元连接菜单
    std::string ListNeuronConnectionsMenu() const; 
    // 显示移除神经元菜单
    std::string RemoveNeuronMenu() const; 
    // 显示连接神经元菜单
    std::string ConnectNeuronsMenu() const; 
    // 显示插入神经元菜单
    std::string InsertNeuronMenu() const; 
        
    // 统计与推理功能
    // 显示统计信息菜单
    std::string StatisticsMenu() const; 
    // 显示验证网络菜单
    std::string ValidateNetworkMenu() const;
    // 显示推理功能菜单
    std::string InferenceMenu() const; 

};
#endif // VIEW_NN_HPP