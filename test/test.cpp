#include "Dx12Utils.hpp"

int main()
{
    RootSignatureBuilder builder;
    builder.addCBVDescriptorRange(1, 0, 0, D3D12_SHADER_VISIBILITY_PIXEL);
    builder.addSRVDescriptorRange(1, 0, 0, D3D12_SHADER_VISIBILITY_PIXEL);
    ComPtr<ID3D12RootSignature> rootSignature =builder.buildRootSignature();
    
    return 0;
}