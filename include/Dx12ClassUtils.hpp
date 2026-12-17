#pragma once
#include "Dx12Core.hpp"
#include "Dx12FncUtils.hpp"
#include <dxcapi.h>

#include <memory>
#include <string>
#include <vector>
#include <unordered_map>
#include <queue>


class CmdListManager {
  ComPtr<ID3D12PipelineState> pso_{nullptr};
  ComPtr<ID3D12GraphicsCommandList10> cmdList_{nullptr};
  ComPtr<ID3D12CommandAllocator> cmdAllocator_{nullptr};
  ComPtr<ID3D12CommandQueue> localQueue_{nullptr};

  ComPtr<ID3D12Fence> fence_{nullptr};
  HANDLE fenceEvent_{nullptr};

  D3D12_COMMAND_LIST_TYPE queueType_{D3D12_COMMAND_LIST_TYPE_DIRECT};

  void init();

public:
  enum clStatus : bool { eBusy = true, eIdle = false };

  ~CmdListManager();
  CmdListManager(D3D12_COMMAND_LIST_TYPE type = D3D12_COMMAND_LIST_TYPE_DIRECT);
  CmdListManager(ComPtr<ID3D12PipelineState> pso);

  ID3D12GraphicsCommandList10 *operator->() { return cmdList_.Get(); }

  void execute();
  void close();
  clStatus getStatus() const;
  void wait();
  void reset();
};

class RootSignatureBuilder {
  struct RootParameterDesc {
    RootParameterDesc(
        D3D12_DESCRIPTOR_RANGE_TYPE rangeType = D3D12_DESCRIPTOR_RANGE_TYPE_SRV,
        uint32_t numDescriptors = 0, uint32_t shaderRegister = 0,
        uint32_t registerSpace = 0, uint32_t num32BitValues = 0,
        D3D12_SHADER_VISIBILITY shaderVisibility = D3D12_SHADER_VISIBILITY_ALL)
        : rangeType(rangeType), num32BitValues(num32BitValues),
          numDescriptors(numDescriptors), shaderRegister(shaderRegister),
          registerSpace(registerSpace), shaderVisibility(shaderVisibility) {}

    D3D12_DESCRIPTOR_RANGE_TYPE rangeType{D3D12_DESCRIPTOR_RANGE_TYPE_SRV};
    uint32_t num32BitValues{0};
    uint32_t numDescriptors{0};
    uint32_t shaderRegister{0};
    uint32_t registerSpace{0};
    D3D12_SHADER_VISIBILITY shaderVisibility{D3D12_SHADER_VISIBILITY_ALL};

    D3D12_DESCRIPTOR_RANGE1 getDescriptorRange() const {
      D3D12_DESCRIPTOR_RANGE1 descriptorRange{};
      descriptorRange.RangeType = rangeType;
      descriptorRange.NumDescriptors = numDescriptors;
      descriptorRange.BaseShaderRegister = shaderRegister;
      descriptorRange.RegisterSpace = registerSpace;
      descriptorRange.Flags = D3D12_DESCRIPTOR_RANGE_FLAG_DATA_STATIC;
      descriptorRange.OffsetInDescriptorsFromTableStart =
          D3D12_DESCRIPTOR_RANGE_OFFSET_APPEND;
      return descriptorRange;
    }
  };

  struct RootParameter {
    D3D12_DESCRIPTOR_RANGE1 descriptorRange{};
    D3D12_ROOT_PARAMETER1 rootParameter{};
    RootParameter(RootParameterDesc const &desc) {
      if (desc.num32BitValues > 0) {
        rootParameter.ParameterType = D3D12_ROOT_PARAMETER_TYPE_32BIT_CONSTANTS;
        rootParameter.Constants.Num32BitValues = desc.num32BitValues;
        rootParameter.Constants.ShaderRegister = desc.shaderRegister;
        rootParameter.Constants.RegisterSpace = desc.registerSpace;
        rootParameter.ShaderVisibility = desc.shaderVisibility;
      } else {
        descriptorRange = desc.getDescriptorRange();
        rootParameter.ParameterType =
            D3D12_ROOT_PARAMETER_TYPE_DESCRIPTOR_TABLE;
        rootParameter.DescriptorTable.NumDescriptorRanges = 1;
        rootParameter.DescriptorTable.pDescriptorRanges = &descriptorRange;
        rootParameter.ShaderVisibility = desc.shaderVisibility;
      }
    }
  };
  std::vector<D3D12_STATIC_SAMPLER_DESC1> staticSamplers_;
  std::vector<RootParameterDesc> descriptorRanges_;

public:
  void addSRVDescriptorRange(
      uint32_t numDescriptors, uint32_t baseShaderRegister,
      uint32_t registerSpace = 0,
      D3D12_SHADER_VISIBILITY shaderVisibility = D3D12_SHADER_VISIBILITY_ALL);
  void addCBVDescriptorRange(
      uint32_t numDescriptors, uint32_t baseShaderRegister,
      uint32_t registerSpace = 0,
      D3D12_SHADER_VISIBILITY shaderVisibility = D3D12_SHADER_VISIBILITY_ALL);
  void addUAVDescriptorRange(
      uint32_t numDescriptors, uint32_t baseShaderRegister,
      uint32_t registerSpace = 0,
      D3D12_SHADER_VISIBILITY shaderVisibility = D3D12_SHADER_VISIBILITY_ALL);
  void add32BitConstants(
      uint32_t num32BitValues, uint32_t shaderRegister,
      uint32_t registerSpace = 0,
      D3D12_SHADER_VISIBILITY shaderVisibility = D3D12_SHADER_VISIBILITY_ALL);
  void addSamplerDescriptor(uint32_t shaderRegister,
                            uint32_t registerSpace = 0);

  ComPtr<ID3D12RootSignature> buildRootSignature(
      D3D12_ROOT_SIGNATURE_FLAGS flags =
          D3D12_ROOT_SIGNATURE_FLAG_ALLOW_INPUT_ASSEMBLER_INPUT_LAYOUT);
};

enum class ShaderTarget { eVertex, ePixel, eCompute, eDomain };

enum ShaderFlags {
  ShaderFlagsNone = 0,
  ShaderFlagsDebug = 1 << 0,
  ShaderFlagsSkipOptimization = 1 << 1,
  ShaderFlagsOptimizationLevel0 = 1 << 2,
  ShaderFlagsOptimizationLevel1 = 1 << 3,
  ShaderFlagsOptimizationLevel2 = 1 << 4,
  ShaderFlagsOptimizationLevel3 = 1 << 5
};

class Dx12ShaderCompile {
	ComPtr<IDxcUtils> utils;
	ComPtr<IDxcCompiler3> compiler;
	ComPtr<IDxcLibrary> library;
	ComPtr<IDxcIncludeHandler> includeHandler;

public:
	Dx12ShaderCompile();

	ComPtr<IDxcBlob>
	loadFromFile(const std::wstring &filePath, const std::wstring &entryPoint,
               const ShaderTarget target,
               const ShaderFlags flag = ShaderFlags::ShaderFlagsNone);
};
