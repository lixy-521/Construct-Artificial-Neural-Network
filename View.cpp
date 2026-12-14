//---------------------------------------------------------------------
//【文件名】 View.cpp
//【功能模块和目的】 实现视图类
//【开发者及日期】 李翔宇 2025.7.24
//【更改记录】 
//---------------------------------------------------------------------

#include "View.hpp"
#include "Controller.hpp"

#include <iostream>
#include <string>
#include <memory>
#include <cstddef>
#include <iomanip>

using namespace std;

// 简化类型名称
using RES = Controller::RES;
using NetworkInfo = Controller::NetworkInfo;
using NetworkInfoList = Controller::NetworkInfoList;

//---------------------------------------------------------------------
//【函数名称】 View (构造函数)
//【函数功能】 初始化视图并显示主菜单
//【参数】 无
//【返回值】 无
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
View::View(){
    cout << MainMenu() << endl;
}

//---------------------------------------------------------------------
//【函数名称】 MainMenu
//【函数功能】 显示并处理主菜单选项
//【参数】 无
//【返回值】 string: 开发者信息
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
string View::MainMenu() const{
    shared_ptr<Controller> ctrl = Controller::GetInstance();
    string selection;

    while (selection != "1" && selection != "2" && selection != "3" &&
           selection != "4" && selection != "5" && selection != "6" &&
           selection != "7" && selection != "8" && selection != "9" &&
           selection != "10" && selection != "11" && selection != "12" &&
           selection != "13" && selection != "14" && selection != "15" &&
           selection != "16" && selection != "17" && selection != "18"){
        cout << "--- 神经网络管理器 ---" << endl;
        cout << "1. 列出所有网络" << endl;
        cout << "2. 创建新网络" << endl;
        cout << "3. 导入网络" << endl;
        cout << "4. 导出网络" << endl;
        cout << "5. 选择当前网络" << endl;
        cout << "6. 列出所有层" << endl;
        cout << "7. 添加新层" << endl;
        cout << "8. 删除层" << endl;
        cout << "9. 列出层中的神经元" << endl;
        cout << "10. 修改神经元:(设置偏置值,设置激活函数,查看连接,删除神经元)" << endl;
        cout << "11. 添加神经元" << endl;
        cout << "12. 删除神经元" << endl;
        cout << "13. 列出神经元连接" << endl;
        cout << "14. 连接神经元" << endl;  
        cout << "15. 查看统计信息" << endl;
        cout << "16. 验证网络合理性" << endl;
        cout << "17. 执行推理" << endl;
        cout << "18. 退出" << endl
             << "请输入选项(1-18):";

        getline(cin, selection);

        if (selection == "1"){
            cout << ListNetworksMenu() << endl;
        }
        else if (selection == "2"){
            cout << CreateNetworkMenu() << endl;
        }
        else if (selection == "3"){
            cout << ImportNetworkMenu() << endl;
        }
        else if (selection == "4"){
            cout << ExportNetworkMenu() << endl;
        }
        else if (selection == "5"){
            cout << SelectNetworkMenu() << endl;
        }
        else if (selection == "6"){
            cout << ListLayersMenu() << endl;
        }
        else if (selection == "7"){
            cout << AddLayerMenu() << endl;
        }
        else if (selection == "8"){
            cout << RemoveLayerMenu() << endl;
        }
        else if (selection == "9"){
            cout << ListNeuronsMenu() << endl;
        }
        else if (selection == "10"){
            cout << ModifyNeuronMenu() << endl;
        }
        else if (selection == "11") { 
            cout << InsertNeuronMenu() << endl;
        }   
        else if (selection == "12"){
            cout << RemoveNeuronMenu() << endl;
        }
        else if (selection == "13"){
            cout << ListNeuronConnectionsMenu() << endl;
        }
        else if (selection == "14"){
            cout << ConnectNeuronsMenu() << endl;  
        }
        else if (selection == "15"){
            cout << StatisticsMenu() << endl;
        }
        else if (selection == "16"){
            cout << ValidateNetworkMenu() << endl;
        }
        else if (selection == "17"){
            cout << InferenceMenu() << endl;
        }
        else if (selection == "18"){
            break;
        }
        selection.clear();
    }
    return "开发人员: [李翔宇]";
}

//---------------------------------------------------------------------
//【函数名称】 ListNetworksMenu
//【函数功能】 显示并处理网络列表菜单
//【参数】 无
//【返回值】 string: 空字符串
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
string View::ListNetworksMenu() const{
    shared_ptr<Controller> ctrl = Controller::GetInstance();
    NetworkInfoList infoList;
    string selection;

    while (selection != "Y" && selection != "y"){
        ctrl->ListNetworks(infoList);
        cout << endl
             << "--- 列出所有网络 ---" << endl;
        cout << "共有 " << infoList.size() << " 个网络" << endl;

        for (size_t i = 0; i < infoList.size(); ++i){
            const auto& net = infoList[i];
            cout << "网络[" << i << "]: " << net.Name
                 << " (层数: " << net.LayerCount
                 << ", 神经元数: " << net.NeuronCount << ")" << endl;
        }

        selection.clear();
        while (selection != "Y" && selection != "N" &&
               selection != "y" && selection != "n"){
            cout << endl
                 << "返回主菜单? (Y/N):";
            getline(cin, selection);
        }
    }
    return "";
}

//---------------------------------------------------------------------
//【函数名称】 CreateNetworkMenu
//【函数功能】 显示并处理创建网络菜单
//【参数】 无
//【返回值】 string: 空字符串
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
string View::CreateNetworkMenu() const{
    shared_ptr<Controller> ctrl = Controller::GetInstance();
    string selection;

    while (selection != "Y" && selection != "y"){
        cout << endl
             << "--- 创建新网络 ---" << endl;
        cout << "输入网络名称: ";
        string name;
        getline(cin, name);

        RES res = ctrl->CreateAndSetToCurrent(name);
        if (res == RES::OK){
            cout << "网络创建成功。" << endl;
            cout << "网络[" << ctrl->CurrentNetworkIndex << "] 已设为当前网络" << endl;
        }
        else{
            cout << "错误: " << ctrl->RES_STR[static_cast<int>(res)] << endl;
        }

        selection.clear();
        while (selection != "Y" && selection != "N" &&
               selection != "y" && selection != "n"){
            cout << endl
                 << "返回主菜单? (Y/N? 输入N继续创建新网络):";
            getline(cin, selection);
        }
    }
    return "";
}

//---------------------------------------------------------------------
//【函数名称】 ImportNetworkMenu
//【函数功能】 显示并处理导入网络菜单
//【参数】 无
//【返回值】 string: 空字符串
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
string View::ImportNetworkMenu() const
{
    shared_ptr<Controller> ctrl = Controller::GetInstance();
    NetworkInfoList infoList;
    string selection;

    while (selection != "Y" && selection != "y"){
        ctrl->ListNetworks(infoList);
        cout << endl
             << "--- 导入网络 ---" << endl;
        cout << "输入文件名: ";
        string fileName;
        getline(cin, fileName);

        if (infoList.empty()){
            cout << "没有可用网络。正在创建新网络..." << endl;
            RES res = ctrl->CreateAndSetToCurrent("导入的网络");
            if (res != RES::OK){
                cout << "错误: " << ctrl->RES_STR[static_cast<int>(res)] << endl;
                return "";
            }
        }

        RES res = ctrl->ImportNetwork(fileName, ctrl->CurrentNetworkIndex);
        if (res == RES::OK){
            cout << "网络成功导入到 网络["
                 << ctrl->CurrentNetworkIndex << "]" << endl;
        }
        else{
            cout << "错误: " << ctrl->RES_STR[static_cast<int>(res)] << endl;
        }

        selection.clear();
        while (selection != "Y" && selection != "N" &&
               selection != "y" && selection != "n"){
            cout << endl
                 << "返回主菜单? (Y/N? 输入N继续导入其他网络):";
            getline(cin, selection);
        }
    }
    return "";
}

//---------------------------------------------------------------------
//【函数名称】 ExportNetworkMenu
//【函数功能】 显示并处理导出网络菜单
//【参数】 无
//【返回值】 string: 空字符串
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
string View::ExportNetworkMenu() const{
    shared_ptr<Controller> ctrl = Controller::GetInstance();
    NetworkInfoList infoList;
    string selection;

    while (selection != "Y" && selection != "y"){
        ctrl->ListNetworks(infoList);
        cout << endl
             << "--- 导出网络 ---" << endl;

        if (infoList.empty()){
            cout << "没有可导出的网络。" << endl;
            return "";
        }

        cout << "输入文件名: ";
        string fileName;
        getline(cin, fileName);

        cout << "选择网络索引 (0-" << infoList.size() - 1 << "): ";
        size_t index;
        cin >> index;
        cin.get(); // 消耗换行符

        RES res = ctrl->ExportNetwork(fileName, index);
        if (res == RES::OK){
            cout << "网络[" << index << "] 导出成功" << endl;
        }
        else{
            cout << "错误: " << ctrl->RES_STR[static_cast<int>(res)] << endl;
        }

        selection.clear();
        while (selection != "Y" && selection != "N" &&
               selection != "y" && selection != "n"){
            cout << endl
                 << "返回主菜单? (Y/N? 输入N继续导出其他网络):";
            getline(cin, selection);
        }
    }
    return "";
}

//---------------------------------------------------------------------
//【函数名称】 SelectNetworkMenu
//【函数功能】 显示并处理选择网络菜单
//【参数】 无
//【返回值】 string: 空字符串
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
string View::SelectNetworkMenu() const
{
    shared_ptr<Controller> ctrl = Controller::GetInstance();
    NetworkInfoList infoList;
    string selection;

    while (selection != "Y" && selection != "y"){
        ctrl->ListNetworks(infoList);
        cout << endl
             << "--- 选择当前网络 ---" << endl;

        if (ctrl->CurrentNetworkIndex == SIZE_MAX){
            cout << "当前没有选中的网络" << endl;
        }
        else{
            cout << "当前网络: 网络[" << ctrl->CurrentNetworkIndex << "]" << endl;
        }

        if (infoList.empty()){
            cout << "没有可选的网络。" << endl;
            return "";
        }

        cout << "选择网络索引 (0-" << infoList.size() - 1 << "): ";
        size_t index;
        cin >> index;
        cin.get(); // 消耗换行符

        RES res = ctrl->SelectCurrentNetwork(index);
        if (res == RES::OK){
            cout << "网络[" << index << "] 已设为当前网络" << endl;
        }
        else{
            cout << "错误: " << ctrl->RES_STR[static_cast<int>(res)] << endl;
        }

        selection.clear();
        while (selection != "Y" && selection != "N" &&
               selection != "y" && selection != "n"){
            cout << endl
                 << "返回主菜单? (Y/N):";
            getline(cin, selection);
        }
    }
    return "";
}

//---------------------------------------------------------------------
//【函数名称】 ListNeuronConnectionsMenu
//【函数功能】 显示并处理神经元连接关系菜单
//【参数】 无
//【返回值】 string: 空字符串
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
string View::ListNeuronConnectionsMenu() const{
    shared_ptr<Controller> ctrl = Controller::GetInstance();
    auto network = ctrl->GetNetwork(ctrl->CurrentNetworkIndex);
    string selection;

    while (selection != "Y" && selection != "y"){
        cout << endl
             << "--- 神经元连接关系 ---" << endl;

        if (!network || network->GetLayerSize() == 0){
            cout << "没有可用的层。" << endl;
            return "";
        }

        // 选择层
        for (size_t i = 0; i < network->GetLayerSize(); ++i){
            cout << "层[" << i << "]: " << network->operator[](i).GetID() << endl;
        }

        cout << "选择层索引 (0-" << network->GetLayerSize() - 1 << "): ";
        size_t layerIndex;
        cin >> layerIndex;
        cin.get(); // 消耗换行符

        if (layerIndex >= network->GetLayerSize()){
            cout << "无效的层索引。" << endl;
            continue;
        }

        const auto& layer = network->operator[](layerIndex);
        if (layer.GetNeuronSize() == 0){
            cout << "此层中没有神经元。" << endl;
            continue;
        }

        // 选择神经元
        cout << "层[" << layerIndex << "] 中的神经元列表:" << endl;
        for (size_t i = 0; i < layer.GetNeuronSize(); ++i){
            const auto& neuron = layer.GetNeuron(i);
            cout << "  神经元[" << i << "]: " << neuron.GetID()
                 << " (输入连接: " << neuron.Incoming_GetConnectionCount()
                 << ", 输出连接: " << neuron.Outgoing_GetConnectionCount()
                 << ", 总连接: " << neuron.Total_GetConnectionCount() << ")" << endl;
        }

        cout << "选择神经元索引 (0-" << layer.GetNeuronSize() - 1 << "): ";
        size_t neuronIndex;
        cin >> neuronIndex;
        cin.get(); // 消耗换行符

        if (neuronIndex >= layer.GetNeuronSize()){
            cout << "无效的神经元索引。" << endl;
            continue;
        }

        // 获取并显示连接信息
        const auto& neuron = layer.GetNeuron(neuronIndex);
        const auto outgoing_conns = neuron.GetOutgoingConnections();
        const auto incoming_conns = neuron.Get_incoming_connections();

        cout << endl
             << "神经元[" << neuronIndex << "] 的连接关系:" << endl;
        cout << "ID: " << neuron.GetID() << endl;
        cout << "输入连接数: " << incoming_conns.size() << endl;
        cout << "输出连接数: " << outgoing_conns.size() << endl
             << endl;

        if (!incoming_conns.empty()){
            cout << "输入连接 (来自):" << endl;
            cout << "层\t神经元" << endl;
            cout << "----------------" << endl;
            for (const auto& conn : incoming_conns){
                cout << conn.first << "\t" << conn.second << endl;
            }
        }
        else{
            cout << "此神经元没有输入连接。" << endl;
        }

        if (!outgoing_conns.empty()){
            cout << endl
                 << "输出连接 (去向):" << endl;
            cout << "层\t神经元\t权重" << endl;
            cout << "----------------" << endl;
            for (const auto& conn : outgoing_conns){
                cout << std::get<0>(conn) << "\t"
                     << std::get<1>(conn) << "\t"
                     << std::get<2>(conn) << endl;
            }
        }
        else{
            cout << "此神经元没有输出连接。" << endl;
        }

        selection.clear();
        while (selection != "Y" && selection != "N" &&
               selection != "y" && selection != "n"){
            cout << endl
                 << "返回修改菜单? (Y/N):";
            getline(cin, selection);
        }
    }
    return "";
}

//---------------------------------------------------------------------
//【函数名称】 ListLayersMenu
//【函数功能】 显示并处理层列表菜单
//【参数】 无
//【返回值】 string: 空字符串
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
string View::ListLayersMenu() const{
    shared_ptr<Controller> ctrl = Controller::GetInstance();
    auto network = ctrl->GetNetwork(ctrl->CurrentNetworkIndex);
    string selection;

    while (selection != "Y" && selection != "y"){
        cout << endl
             << "--- 当前网络中的层 ---" << endl;

        if (!network){
            cout << "没有选中的网络。" << endl;
            return "";
        }

        for (size_t i = 0; i < network->GetLayerSize(); ++i){
            const auto& layer = network->operator[](i);
            cout << "层[" << i << "]: " << layer.GetID()
                 << " (神经元数: " << layer.GetNeuronSize() << ")" << endl;
        }

        selection.clear();
        while (selection != "Y" && selection != "N" &&
               selection != "y" && selection != "n"){
            cout << endl
                 << "返回修改菜单? (Y/N):";
            getline(cin, selection);
        }
    }
    return "";
}

//---------------------------------------------------------------------
//【函数名称】 AddLayerMenu
//【函数功能】 显示并处理添加网络层的菜单
//【参数】 无
//【返回值】 string: 空字符串
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
string View::AddLayerMenu() const{
    shared_ptr<Controller> ctrl = Controller::GetInstance();
    string selection;

    while (selection != "Y" && selection != "y"){
        cout << endl << "--- 添加新层 ---" << endl;    
        if (ctrl->CurrentNetworkIndex == SIZE_MAX) {
            cout << "当前没有选中的网络，将创建新网络..." << endl;
            RES res = ctrl->CreateAndSetToCurrent("新建网络");
            if (res != RES::OK) {
                cout << "创建网络失败: " << ctrl->RES_STR[static_cast<int>(res)] << endl;
                return "";
            }
        }

        auto network = ctrl->GetNetwork(ctrl->CurrentNetworkIndex);
        cout << "当前网络结构:" << endl;
        for (size_t i = 0; i < network->GetLayerSize(); ++i) {
            cout << "[" << i << "] " << network->operator[](i).GetID() 
                 << " (" << network->operator[](i).GetNeuronSize() << "个神经元)" << endl;
        }

        size_t insertPos = network->GetLayerSize();
        cout << "输入要插入的位置 (0-" << network->GetLayerSize() << ", 默认" << network->GetLayerSize() << "): ";
        string posInput;
        getline(cin, posInput);
        
        if (!posInput.empty()) {
            try {
                insertPos = stoul(posInput);
                if (insertPos > network->GetLayerSize()) {
                    cout << "位置无效，将添加到末尾" << endl;
                    insertPos = network->GetLayerSize();
                }
            } catch (...) {
                cout << "输入无效，将添加到末尾" << endl;
                insertPos = network->GetLayerSize();
            }
        }

        cout << "输入层名称 (留空使用默认名称): ";
        string name;
        getline(cin, name);
        if (name.empty()) {
            name = "Layer_" + std::to_string(insertPos);
        }

        size_t neuronCount = 0;
        while (true) {
            cout << "输入神经元数量 (可以是0): ";
            string countInput;
            getline(cin, countInput);
            
            try {
                if (!countInput.empty()) {
                    neuronCount = stoul(countInput);
                }
                break;
            } catch (...) {
                cout << "请输入有效的数字" << endl;
            }
        }
 
        size_t inputSize = 0;
        if (insertPos > 0 && network->GetLayerSize() > 0) {
            size_t prevLayerIndex = (insertPos == 0) ? 0 : insertPos - 1;
            if (prevLayerIndex < network->GetLayerSize()) {
                inputSize = network->operator[](prevLayerIndex).GetNeuronSize();
            }
        } else {
            inputSize = neuronCount;
        }

        cout << "自动设置输入大小为: " << inputSize << endl;
        Layer newLayer(name, neuronCount, inputSize);

        RES res;
        if (insertPos == network->GetLayerSize()) {
            res = ctrl->AppendLayerToCurrentNetwork(std::move(newLayer));
        } else {
            res = ctrl->InsertLayerAt(ctrl->CurrentNetworkIndex, insertPos, std::move(newLayer));
        }

        if (res == RES::OK){
            cout << "层添加成功，位置: " << insertPos << endl;
            cout << "注意: 相邻层的连接已被自动断开，需要手动重新连接" << endl;
            
            network = ctrl->GetNetwork(ctrl->CurrentNetworkIndex);
            cout << "更新后的网络结构:" << endl;
            for (size_t i = 0; i < network->GetLayerSize(); ++i) {
                const auto& layer = network->operator[](i);
                size_t inputConnections = 0;
                size_t outputConnections = 0;
                
                if (i > 0) {
                    for (size_t n = 0; n < layer.GetNeuronSize(); ++n) {
                        inputConnections += layer.GetNeuron(n).Incoming_GetConnectionCount();
                    }
                }
                
                if (i < network->GetLayerSize() - 1) {
                    for (size_t n = 0; n < layer.GetNeuronSize(); ++n) {
                        outputConnections += layer.GetNeuron(n).Outgoing_GetConnectionCount();
                    }
                }
                
                cout << "[" << i << "] " << layer.GetID() 
                     << " (" << layer.GetNeuronSize() << "个神经元)"
                     << " 输入连接:" << inputConnections
                     << " 输出连接:" << outputConnections << endl;
            }
        } else {
            cout << "错误: " << ctrl->RES_STR[static_cast<int>(res)] << endl;
        }

        selection.clear();
        while (selection != "Y" && selection != "N" &&
               selection != "y" && selection != "n") {
            cout << endl << "返回主菜单? (Y/N? 输入N继续添加其他层):";
            getline(cin, selection);
        }
    }
    return "";
}

//---------------------------------------------------------------------
//【函数名称】 RemoveLayerMenu
//【函数功能】 显示并处理删除网络层的菜单
//【参数】 无
//【返回值】 string: 空字符串
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
string View::RemoveLayerMenu() const{
    shared_ptr<Controller> ctrl = Controller::GetInstance();
    auto network = ctrl->GetNetwork(ctrl->CurrentNetworkIndex);
    string selection;

    while (selection != "Y" && selection != "y"){
        cout << endl
             << "--- 删除层 ---" << endl;

        if (!network || network->GetLayerSize() == 0){
            cout << "没有可删除的层。" << endl;
            return "";
        }

        for (size_t i = 0; i < network->GetLayerSize(); ++i){
            cout << "层[" << i << "]: " << network->operator[](i).GetID() << endl;
        }

        cout << "输入要删除的层索引 (0-" << network->GetLayerSize() - 1 << "): ";
        size_t index;
        cin >> index;
        cin.get(); // 消耗换行符

        RES res = ctrl->RemoveLayerFromCurrentNetwork(index);
        if (res == RES::OK){
            cout << "层删除成功。" << endl;
        }
        else{
            cout << "错误: " << ctrl->RES_STR[static_cast<int>(res)] << endl;
        }

        selection.clear();
        while (selection != "Y" && selection != "N" &&
               selection != "y" && selection != "n"){
            cout << endl
                 << "返回修改菜单? (Y/N? 输入N继续删除其他层):";
            getline(cin, selection);
        }
    }
    return "";
}

//---------------------------------------------------------------------
//【函数名称】 ListNeuronsMenu
//【函数功能】 显示并处理列出层中神经元的菜单
//【参数】 无
//【返回值】 string: 空字符串
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
string View::ListNeuronsMenu() const {
    shared_ptr<Controller> ctrl = Controller::GetInstance();
    auto network = ctrl->GetNetwork(ctrl->CurrentNetworkIndex);
    string selection;

    while (selection != "Y" && selection != "y") {
        cout << endl << "--- 列出层中的神经元 ---" << endl;

        if (!network || network->GetLayerSize() == 0) {
            cout << "没有可用的层。" << endl;
            return "";
        }

        // 显示所有层信息
        for (size_t i = 0; i < network->GetLayerSize(); ++i) {
            cout << "层[" << i << "]: " << network->operator[](i).GetID()
                 << " (神经元数: " << network->operator[](i).GetNeuronSize() << ")" << endl;
        }

        cout << "选择层索引 (0-" << network->GetLayerSize() - 1 << "): ";
        size_t layerIndex;
        cin >> layerIndex;
        cin.get(); // 消耗换行符

        if (layerIndex >= network->GetLayerSize()) {
            cout << "无效的层索引。" << endl;
            continue;
        }

        const auto& layer = network->operator[](layerIndex);
        cout << endl << "层[" << layerIndex << "]中的神经元:" << endl;

        for (size_t i = 0; i < layer.GetNeuronSize(); ++i) {
            const auto& neuron = layer.GetNeuron(i);
            cout << "调试信息 - 神经元 " << i << " 地址: " << &neuron << endl;
        }

        // 显示每个神经元的详细信息
        for (size_t i = 0; i < layer.GetNeuronSize(); ++i) {
            const auto& neuron = layer.GetNeuron(i);
            cout << "  神经元[" << i << "]:" << endl;
            cout << "    ID: " << neuron.GetID() << endl;
            cout << "    偏置: " << neuron.GetBias() << endl;
            cout << "    激活函数: " << neuron.GetActivationFunction().Name() << endl;
        }

        selection.clear();
        while (selection != "Y" && selection != "N" &&
               selection != "y" && selection != "n") {
            cout << endl << "返回修改菜单? (Y/N):";
            getline(cin, selection);
        }
    }
    return "";
}

//---------------------------------------------------------------------
//【函数名称】 ModifyNeuronMenu
//【函数功能】 显示并处理修改神经元属性的菜单
//【参数】 无
//【返回值】 string: 状态信息
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
string View::ModifyNeuronMenu() const{
    shared_ptr<Controller> ctrl = Controller::GetInstance();
    string selection;

    if (ctrl->CurrentNetworkIndex == SIZE_MAX) {
        return "没有选中的网络。请先选择一个网络。";
    }

    auto network = ctrl->GetNetwork(ctrl->CurrentNetworkIndex);
    if (!network || network->GetLayerSize() == 0) {
        return "当前网络中没有层。";
    }

    // 显示层信息
    cout << "当前网络中的层:" << endl;
    for (size_t i = 0; i < network->GetLayerSize(); ++i) {
        cout << "层[" << i << "]: " << network->operator[](i).GetID()
             << " (神经元数: " << network->operator[](i).GetNeuronSize() << ")" << endl;
    }

    // 获取层索引
    size_t layerIdx;
    while (true) {
        cout << "输入层索引 (0-" << network->GetLayerSize() - 1 << "): ";
        getline(cin, selection);
        try {
            layerIdx = stoul(selection);
            if (layerIdx >= network->GetLayerSize()) {
                cout << "错误: 层索引超出范围!" << endl;
                continue;
            }
            break;
        } catch (...) {
            cout << "错误: 请输入有效的数字!" << endl;
        }
    }

    // 获取神经元索引
    const auto& layer = network->operator[](layerIdx);
    size_t neuronIdx;
    while (true) {
        cout << "输入神经元索引 (0-" << layer.GetNeuronSize() - 1 << "): ";
        getline(cin, selection);
        try {
            neuronIdx = stoul(selection);
            if (neuronIdx >= layer.GetNeuronSize()) {
                cout << "错误: 神经元索引超出范围!" << endl;
                continue;
            }
            break;
        } catch (...) {
            cout << "错误: 请输入有效的数字!" << endl;
        }
    }

    while (true){
        cout << "--- 修改神经元 [" << layerIdx << "][" << neuronIdx << "] ---" << endl;
        cout << "1. 设置偏置值" << endl;
        cout << "2. 设置激活函数" << endl;
        cout << "3. 查看连接" << endl;
        cout << "4. 删除神经元" << endl;
        cout << "5. 返回上一层" << endl;
        cout << "请输入选项(1-4): ";

        getline(cin, selection);
        if (selection == "1") {
            cout << "输入新的偏置值: ";
            getline(cin, selection);
            double bias = stod(selection);
            ctrl->SetNeuronBias(ctrl->CurrentNetworkIndex, layerIdx, neuronIdx, bias);
            cout << "偏置值已更新" << endl;
        }
        else if (selection == "2") {
            cout << "--- 选择激活函数 ---" << endl;
            cout << "1. Linear (线性)" << endl;
            cout << "2. Sigmoid (S型)" << endl;
            cout << "3. Tanh (双曲正切)" << endl;
            cout << "4. ReLU (修正线性单元)" << endl;
            cout << "5. 返回" << endl;
            cout << "请输入选项(1-5): ";

            getline(cin, selection);
            if (selection >= "1" && selection <= "4") {
                int actType = stoi(selection);
                ctrl->SetNeuronActivation(ctrl->CurrentNetworkIndex, layerIdx, neuronIdx, 
                    static_cast<Controller::ActivationType>(actType-1));
                cout << "激活函数已更新" << endl;
            }
        }
        else if (selection == "3") {
            cout << ListNeuronConnectionsMenu() << endl;
        }
        else if (selection == "4") {
            cout << RemoveNeuronMenu() << endl;
        }
        else if (selection == "5") {
            break;
        }
        cout << "按回车键继续...";
        cin.ignore();
    }
    return "";
}

//---------------------------------------------------------------------
//【函数名称】 RemoveNeuronMenu
//【函数功能】 显示并处理删除神经元的菜单
//【参数】 无
//【返回值】 string: 空字符串
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
string View::RemoveNeuronMenu() const{
    shared_ptr<Controller> ctrl = Controller::GetInstance();
    auto network = ctrl->GetNetwork(ctrl->CurrentNetworkIndex);
    string selection;

    while (selection != "Y" && selection != "y"){
        cout << endl
             << "--- 删除神经元 ---" << endl;

        if (!network || network->GetLayerSize() == 0){
            cout << "没有可用的层。" << endl;
            return "";
        }

        // 选择层
        for (size_t i = 0; i < network->GetLayerSize(); ++i){
            cout << "层[" << i << "]: " << network->operator[](i).GetID() << endl;
        }

        cout << "选择层索引 (0-" << network->GetLayerSize() - 1 << "): ";
        size_t layerIndex;
        cin >> layerIndex;
        cin.get(); // 消耗换行符

        if (layerIndex >= network->GetLayerSize()){
            cout << "无效的层索引。" << endl;
            continue;
        }

        const auto& layer = network->operator[](layerIndex);
        if (layer.GetNeuronSize() == 0){
            cout << "此层中没有神经元。" << endl;
            continue;
        }

        // 选择神经元
        cout << "层[" << layerIndex << "] 中的神经元列表:" << endl;
        for (size_t i = 0; i < layer.GetNeuronSize(); ++i){
            const auto& neuron = layer.GetNeuron(i);
            cout << "  神经元[" << i << "]: " << neuron.GetID()
                 << " (连接数: " << neuron.Total_GetConnectionCount() << ")" << endl;
        }

        cout << "选择要删除的神经元索引 (0-" << layer.GetNeuronSize() - 1 << "): ";
        size_t neuronIndex;
        cin >> neuronIndex;
        cin.get(); // 消耗换行符

        if (neuronIndex >= layer.GetNeuronSize()){
            cout << "无效的神经元索引。" << endl;
            continue;
        }

        // 确认删除
        cout << "确定要删除神经元[" << neuronIndex << "]? (Y/N): ";
        string confirm;
        getline(cin, confirm);

        if (confirm == "Y" || confirm == "y"){
            RES res = ctrl->RemoveNeuronFromCurrentNetwork(layerIndex, neuronIndex);
            if (res == RES::OK){
                cout << "神经元删除成功。" << endl;
            }
            else{
                cout << "错误: " << ctrl->RES_STR[static_cast<int>(res)] << endl;
            }
        }

        selection.clear();
        while (selection != "Y" && selection != "N" &&
               selection != "y" && selection != "n"){
            cout << endl
                 << "返回修改菜单? (Y/N):";
            getline(cin, selection);
        }
    }
    return "";
}

//---------------------------------------------------------------------
//【函数名称】 ConnectNeuronsMenu
//【函数功能】 显示并处理连接神经元的菜单
//【参数】 无
//【返回值】 string: 空字符串
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
string View::ConnectNeuronsMenu() const{
    shared_ptr<Controller> ctrl = Controller::GetInstance();
    auto network = ctrl->GetNetwork(ctrl->CurrentNetworkIndex);
    string selection;

    while (selection != "Y" && selection != "y"){
        cout << endl
             << "--- 连接神经元 ---" << endl;

        if (!network || network->GetLayerSize() < 2){
            cout << "网络需要至少2层才能连接神经元。" << endl;
            return "";
        }

        // 选择源层和神经元
        cout << "可用层:" << endl;
        for (size_t i = 0; i < network->GetLayerSize(); ++i){
            cout << "层[" << i << "]: " << network->operator[](i).GetID()
                 << " (神经元数: " << network->operator[](i).GetNeuronSize() << ")" << endl;
        }

        cout << "选择源层索引 (0-" << network->GetLayerSize() - 1 << "): ";
        size_t fromLayerIndex;
        cin >> fromLayerIndex;
        cin.get(); // 消耗换行符

        if (fromLayerIndex >= network->GetLayerSize()){
            cout << "无效的层索引。" << endl;
            continue;
        }

        const auto& fromLayer = network->operator[](fromLayerIndex);
        cout << "层[" << fromLayerIndex << "]中的神经元:" << endl;
        for (size_t i = 0; i < fromLayer.GetNeuronSize(); ++i){
            cout << "  神经元[" << i << "]" << endl;
        }

        cout << "选择源神经元索引 (0-" << fromLayer.GetNeuronSize() - 1 << "): ";
        size_t fromNeuronIndex;
        cin >> fromNeuronIndex;
        cin.get();

        if (fromNeuronIndex >= fromLayer.GetNeuronSize()){
            cout << "无效的神经元索引。" << endl;
            continue;
        }

        // 选择目标层和神经元  只能选择相邻层
        
        vector<size_t> availableLayers;
        if (fromLayerIndex > 0)
            availableLayers.push_back(fromLayerIndex - 1);
        if (fromLayerIndex < network->GetLayerSize() - 1)
            availableLayers.push_back(fromLayerIndex + 1);

        cout << "可连接的目标层:" << endl;
        for (size_t layerIdx : availableLayers){
            cout << "层[" << layerIdx << "]: " << network->operator[](layerIdx).GetID() << endl;
        }

        cout << "选择目标层索引: ";
        size_t toLayerIndex;
        cin >> toLayerIndex;
        cin.get();

        if (find(availableLayers.begin(), availableLayers.end(), toLayerIndex) == availableLayers.end()){
            cout << "无效的目标层索引，必须是相邻层。" << endl;
            continue;
        }

        const auto& toLayer = network->operator[](toLayerIndex);
        cout << "层[" << toLayerIndex << "]中的神经元:" << endl;
        for (size_t i = 0; i < toLayer.GetNeuronSize(); ++i){
            cout << "  神经元[" << i << "]" << endl;
        }

        cout << "选择目标神经元索引 (0-" << toLayer.GetNeuronSize() - 1 << "): ";
        size_t toNeuronIndex;
        cin >> toNeuronIndex;
        cin.get();

        if (toNeuronIndex >= toLayer.GetNeuronSize()){
            cout << "无效的神经元索引。" << endl;
            continue;
        }

        // 输入权重
        cout << "输入连接权重 (默认1.0): ";
        double weight = 1.0;
        string weightInput;
        getline(cin, weightInput);
        if (!weightInput.empty()){
            try{
                weight = stod(weightInput);
            }
            catch (...){
                cout << "无效的权重值，使用默认值1.0" << endl;
            }
        }

        // 执行连接
        RES res = ctrl->ConnectNeuronsInCurrentNetwork(
            fromLayerIndex, fromNeuronIndex,
            toLayerIndex, toNeuronIndex,
            weight);

        if (res == RES::OK){
            cout << "神经元连接成功！" << endl;

            // 显示连接详情
            const auto& fromNeuron = fromLayer.GetNeuron(fromNeuronIndex);
            cout << "连接详情:" << endl;
            cout << "  源: 层[" << fromLayerIndex << "] 神经元[" << fromNeuronIndex << "]" << endl;
            cout << "  目标: 层[" << toLayerIndex << "] 神经元[" << toNeuronIndex << "]" << endl;
            cout << "  权重: " << weight << endl;
        }
        else{
            cout << "连接失败: " << ctrl->RES_STR[static_cast<int>(res)] << endl;
        }

        selection.clear();
        while (selection != "Y" && selection != "N" &&
               selection != "y" && selection != "n"){
            cout << endl
                 << "返回修改菜单? (Y/N):";
            getline(cin, selection);
        }
    }
    return "";
}

//---------------------------------------------------------------------
//【函数名称】 StatisticsMenu
//【函数功能】 显示并处理网络统计信息菜单
//【参数】 无
//【返回值】 string: 空字符串
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
string View::StatisticsMenu() const{
    shared_ptr<Controller> ctrl = Controller::GetInstance();
    Controller::NetworkStatistics stats;
    string selection;

    while (selection != "Y" && selection != "y"){
        cout << endl
             << "--- 网络统计信息 ---" << endl;

        if (ctrl->CurrentNetworkIndex == SIZE_MAX){
            cout << "没有选中的网络。请先选择一个网络。" << endl;
            return "";
        }

        RES res = ctrl->GetCurrentNetworkStatistics(stats);
        if (res != RES::OK){
            cout << "获取统计信息失败: " << ctrl->RES_STR[static_cast<int>(res)] << endl;
            return "";
        }

        // 以表格形式显示统计信息
        cout << "+---------------------+---------------------+" << endl;
        cout << "| 统计项             | 数量                |" << endl;
        cout << "+---------------------+---------------------+" << endl;
        cout << "| 总层数             | " << setw(19) << stats.totalLayers << " |" << endl;
        cout << "| 总神经元数         | " << setw(19) << stats.totalNeurons << " |" << endl;
        cout << "| 总突触数       | " << setw(19) << stats.totalSynapses/2 << " |" << endl;
        cout << "+---------------------+---------------------+" << endl;

        // 计算平均连接数
        if (stats.totalNeurons > 0){
            double avgConnections = static_cast<double>(stats.totalSynapses) / stats.totalNeurons;
            cout << "| 平均每个神经元连接数 | " << setw(19) << fixed << setprecision(4) << avgConnections << " |" << endl;
            cout << "+---------------------+---------------------+" << endl;
        }

        selection.clear();
        while (selection != "Y" && selection != "N" &&
               selection != "y" && selection != "n"){
            cout << endl
                 << "返回主菜单? (Y/N):";
            getline(cin, selection);
        }
    }
    return "";
}

//---------------------------------------------------------------------
//【函数名称】 ValidateNetworkMenu
//【函数功能】 显示并处理网络验证菜单
//【参数】 无
//【返回值】 string: 空字符串
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
string View::ValidateNetworkMenu() const{
    shared_ptr<Controller> ctrl = Controller::GetInstance();
    string selection;
    bool isValid;

    while (selection != "Y" && selection != "y"){
        cout << endl
             << "--- 网络验证 ---" << endl;

        if (ctrl->CurrentNetworkIndex == SIZE_MAX){
            cout << "错误：未选择网络！请先选择或创建一个网络。" << endl;
            return "";
        }

        RES res = ctrl->ValidateCurrentNetwork(isValid);
        if (res != RES::OK){
            cout << "验证失败：" << ctrl->RES_STR[static_cast<int>(res)] << endl;
            return "";
        }

        if (isValid){
            cout << "网络结构合理，可以正常使用。" << endl;
        }
        else{
            cout << "警告：网络结构存在问题！" << endl;
            cout << "可能的问题：" << endl;
            cout << "- 某些神经元未正确连接" << endl;
            cout << "- 输入/输出层不匹配" << endl;
            cout << "- 权重或偏置异常" << endl;
        }

        selection.clear();
        while (selection != "Y" && selection != "N" &&
               selection != "y" && selection != "n"){
            cout << endl
                 << "返回主菜单？(Y/N): ";
            getline(cin, selection);
        }
    }
    return "";
}

//---------------------------------------------------------------------
//【函数名称】 InferenceMenu
//【函数功能】 显示并处理网络推理菜单
//【参数】 无
//【返回值】 string: 空字符串
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
string View::InferenceMenu() const{
    shared_ptr<Controller> ctrl = Controller::GetInstance();
    auto network = ctrl->GetNetwork(ctrl->CurrentNetworkIndex);
    string selection;

    // Check if network exists
    if (!network || network->GetLayerSize() == 0){
        cout << "没有可用的网络或网络中没有层。" << endl;
        return "";
    }

    auto& input_layer = network->operator[](0);
    auto& output_layer = network->operator[](network->GetLayerSize() - 1);

    cout << "=== 网络结构验证 ===" << endl;
    cout << "输入层大小: " << input_layer.GetNeuronSize() << endl;
    cout << "输出层激活函数: "
         << output_layer.GetNeuron(0).GetActivationFunction().Name() << endl;
    cout << "输出层偏置: "
         << output_layer.GetNeuron(0).GetBias() << endl;

    while (selection != "Y" && selection != "y"){
        cout << endl
             << "--- 神经网络推理 ---" << endl;
        bool isValid = false;
        RES validationResult = ctrl->ValidateCurrentNetwork(isValid);
        
        if (validationResult != RES::OK){
            cout << "网络验证失败: " << ctrl->RES_STR[static_cast<int>(validationResult)] << endl;
            cout << "无法进行推理，请先修复网络结构问题。" << endl;
            system("pause");
            return "";
        }

        if (!isValid){
            cout << "警告：网络结构不合理，无法进行推理！" << endl;
            system("pause");
            return "";
        }

        // 获取输入层信息
        const auto& inputLayer = network->operator[](0);
        size_t inputSize = inputLayer.GetNeuronSize();

        // 调试输出：显示输入层详细信息
        cout << "调试信息 - 输入层详情:" << endl;
        cout << "层ID: " << inputLayer.GetID() << endl;
        cout << "神经元数量: " << inputLayer.GetNeuronSize() << endl;
        cout << "输入大小: " << inputLayer.GetInputSize() << endl;
        cout << "有外部输入: " << (inputLayer.HasExternalInput() ? "是" : "否") << endl;

        // 显示每个神经元的详细信息
        for (size_t i = 0; i < inputLayer.GetNeuronSize(); ++i){
            const auto& neuron = inputLayer.GetNeuron(i);
            cout << "  神经元[" << i << "]:" << endl;
            cout << "    ID: " << neuron.GetID() << endl;
            cout << "    树突数量: " << neuron.DendriteSize() << endl;
            cout << "    有外部输入: " << (neuron.HasExternalInput() ? "是" : "否") << endl;
            cout << "    外部输入权重: " << neuron.Get_external_input_weight() << endl;
        }

        cout << "网络输入层需要 " << inputSize << " 个输入值" << endl;
        cout << "请输入 " << inputSize << " 个数值，用空格分隔:" << endl;

        // 读取输入数据
        vector<double> inputs;
        string inputLine;
        getline(cin, inputLine);
        istringstream iss(inputLine);

        double value;
        while (iss >> value){
            inputs.push_back(value);
        }

        // 检查输入数量是否匹配
        if (inputs.size() != inputSize){
            cout << "错误: 输入数量(" << inputs.size()
                 << ")与网络输入层大小(" << inputSize << ")不匹配" << endl;
            getline(cin, selection);
        }

        // 执行前向传播
        try{
            cout << "调试信息 - 开始前向传播..." << endl;
            network->Forward(inputs);
            vector<double> outputs = network->GetOutputs();
            cout << "调试信息 - 前向传播完成" << endl;

            // 显示结果
            cout << endl
                 << "推理结果:" << endl;
            cout << "输出层大小: " << outputs.size() << endl;

            for (size_t i = 0; i < outputs.size(); ++i){
                cout << "输出[" << i << "]: " << outputs[i] << endl;
            }
        }
        catch (const exception& e){
            cout << "推理过程中发生错误: " << e.what() << endl;

            // 获取更详细的错误信息
            if (dynamic_cast<const std::runtime_error *>(&e)){
                cout << "运行时错误详情: " << e.what() << endl;
            }
        }

        selection.clear();
        while (selection != "Y" && selection != "N" &&
               selection != "y" && selection != "n"){
            cout << endl
                 << "返回主菜单? (Y/N? 输入N继续推理):";
            getline(cin, selection);
        }
    }
    return "";
}

//---------------------------------------------------------------------
//【函数名称】 InsertNeuronMenu
//【函数功能】 显示并处理插入神经元菜单
//【参数】 无
//【返回值】 string: 空字符串
//【开发者及日期】 李翔宇 2025.7.26
//【更改记录】 
//---------------------------------------------------------------------
string View::InsertNeuronMenu() const{
    shared_ptr<Controller> ctrl = Controller::GetInstance();
    string selection;

    while (selection != "Y" && selection != "y") {
        cout << endl << "=== 插入神经元 ===" << endl;
        
        // 检查是否有当前网络
        if (ctrl->CurrentNetworkIndex == SIZE_MAX) {
            cout << "错误: 没有选中的网络" << endl;
            return "";
        }

        // 显示当前网络结构
        auto network = ctrl->GetNetwork(ctrl->CurrentNetworkIndex);
        cout << "当前网络结构:" << endl;
        for (size_t i = 0; i < network->GetLayerSize(); ++i){
            const auto &layer = network->operator[](i);
            cout << "层[" << i << "]: " << layer.GetID()
                 << " (" << layer.GetNeuronSize() << "个神经元)" << endl;
        }

        // 选择层
        size_t layerIndex = 0;
        while (true) {
            cout << "选择要插入的层索引 (0-" << network->GetLayerSize()-1 << "): ";
            getline(cin, selection);
            try {
                layerIndex = stoul(selection);
                if (layerIndex >= network->GetLayerSize()) {
                    cout << "错误: 层索引超出范围" << endl;
                    continue;
                }
                break;
            } catch (...) {
                cout << "错误: 请输入有效数字" << endl;
            }
        }

        const auto& layer = network->operator[](layerIndex);
        
        // 选择插入位置
        size_t position = layer.GetNeuronSize(); // 默认添加到末尾
        cout << "当前层有 " << layer.GetNeuronSize() << " 个神经元" << endl;
        cout << "输入插入位置 (0-" << layer.GetNeuronSize() << ", 默认" << layer.GetNeuronSize() << "): ";
        getline(cin, selection);
        
        if (!selection.empty()) {
            try {
                position = stoul(selection);
                if (position > layer.GetNeuronSize()) {
                    cout << "位置无效，将添加到末尾" << endl;
                    position = layer.GetNeuronSize();
                }
            } catch (...) {
                cout << "输入无效，将添加到末尾" << endl;
                position = layer.GetNeuronSize();
            }
        }

        // 神经元配置
        cout << "输入神经元ID (留空自动生成): ";
        string neuronId;
        getline(cin, neuronId);

        cout << "输入偏置值 (默认0.0): ";
        double bias = 0.0;
        getline(cin, selection);
        if (!selection.empty()) {
            try {
                bias = stod(selection);
            } catch (...) {
                cout << "使用默认偏置值0.0" << endl;
            }
        }

        // 创建神经元
        Neuron newNeuron(neuronId);
        newNeuron.SetBias(bias);
        
        // 设置激活函数
        cout << "选择激活函数:" << endl;
        cout << "1. Linear (线性)" << endl;
        cout << "2. Sigmoid (S型)" << endl;
        cout << "3. Tanh (双曲正切)" << endl;
        cout << "4. ReLU (修正线性单元)" << endl;
        cout << "选择 (1-4, 默认1): ";
        getline(cin, selection);
        
        int actChoice = 1;
        if (!selection.empty()) {
            try {
                actChoice = stoi(selection);
                if (actChoice < 1 || actChoice > 4) actChoice = 1;
            } catch (...) {
                actChoice = 1;
            }
        }
        
        switch (actChoice) {
            case 1: newNeuron.SetActivationFunction(std::make_unique<LinearActivation>()); break;
            case 2: newNeuron.SetActivationFunction(std::make_unique<SigmoidActivation>()); break;
            case 3: newNeuron.SetActivationFunction(std::make_unique<TanhActivation>()); break;
            case 4: newNeuron.SetActivationFunction(std::make_unique<ReLUActivation>()); break;
        }

        // 执行插入
        RES res = ctrl->InsertNeuronAtCurrent(layerIndex, position, std::move(newNeuron));
        
        if (res == RES::OK){
            cout << "神经元插入成功！位置: 层[" << layerIndex << "] 索引[" << position << "]" << endl;
            
            // 显示更新后的神经元列表
            cout << "更新后的神经元列表:" << endl;
            for (size_t i = 0; i < network->operator[](layerIndex).GetNeuronSize(); ++i) {
                const auto& n = network->operator[](layerIndex).GetNeuron(i);
                cout << "  [" << i << "] ID:" << n.GetID() 
                     << " 偏置:" << n.GetBias()
                     << " 激活函数:" << n.GetActivationFunction().Name() << endl;
            }
        } else {
            cout << "错误: " << ctrl->RES_STR[static_cast<int>(res)] << endl;
        }

        // 询问是否继续
        selection.clear();
        while (selection != "Y" && selection != "N" &&
               selection != "y" && selection != "n") {
            cout << endl << "返回主菜单? (Y/N? 输入N继续插入神经元):";
            getline(cin, selection);
        }
    }
    return "";
}