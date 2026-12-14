#ifndef ANN_IMPORTER_HPP
#define ANN_IMPORTER_HPP

#include "Importer.hpp"
#include "AllActivationFunction.hpp"

#include <vector>
#include <tuple>
#include <memory>


class ANNImporter : public Importer {
public:
    // 构造函数
    ANNImporter() = default;
    // 禁止拷贝构造
    ANNImporter(const ANNImporter&) = delete;  
    // 禁止拷贝赋值
    ANNImporter& operator=(const ANNImporter&) = delete;

    // 从文件导入到现有网络
    ImportResult ImportFromFile(const std::string& filename, Network& network) const override;
    // 从字符串导入到现有网络
    ImportResult ImportFromString(const std::string& config, Network& network) const override;
    
    // 原始接口保持兼容
    std::unique_ptr<Network> ImportFromFile(const std::string& filename) const override;
    std::unique_ptr<Network> ImportFromString(const std::string& config) const override;

    
private:
    // 解析单行网络配置
    void ParseLine(const std::string& line, 
                  std::vector<Neuron>& neurons,
                  std::vector<Layer>& layers,
                  std::string& networkName) const;
    // 验证网络结构有效性
    ImportResult ValidateNetwork(const std::vector<Layer>& layers) const;
    // 构建网络层间连接
    void BuildConnections(std::vector<Layer>& layers) const;
};

#endif // ANN_IMPORTER_HPP