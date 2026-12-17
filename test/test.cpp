#include "Dx12Core.hpp"
#include "Dx12Utils.hpp"

int main() {
  RootSignatureBuilder builder;
  builder.addCBVDescriptorRange(1, 0, 0, D3D12_SHADER_VISIBILITY_PIXEL);
  builder.addSRVDescriptorRange(1, 0, 0, D3D12_SHADER_VISIBILITY_PIXEL);
  ComPtr<ID3D12RootSignature> rootSignature = builder.buildRootSignature();

  sg::dxTypes::Blend_Desc blendDesc{};
  sg::dxTypes::Rasterizer_Desc rasterizerDesc{};
  sg::dxTypes::Depth_Stencil_Desc depthStencilDesc{};
  std::vector<D3D12_INPUT_ELEMENT_DESC> inputLayoutDescs{};
  sg::dxTypes::GenericData emptyVShader{};
  sg::dxTypes::GenericData emptyPShader{};

  try {
    auto pso = createPipelineState(
        blendDesc,
        rasterizerDesc,
        depthStencilDesc,
        inputLayoutDescs,
        rootSignature,
        emptyVShader,
        emptyPShader
    );
  } catch (const std::exception& e) {
    std::cout << "Exception caught: " << e.what() << std::endl;
  }

  Dx12Core::pullDebugMessages();
  return 0;
}