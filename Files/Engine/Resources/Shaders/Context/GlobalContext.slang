public interface IMaterial {
    public float4 GetSurfaceData(float2 uv);
}

public interface IBuffer {
    public T Load<T>(uint byte_offset);
}

public struct OpenGLBuffer : IBuffer {
    ByteAddressBuffer buffer;
    
    public T Load<T>(uint byte_offset) {
        return buffer.Load<T>(byte_offset);
    }
}

public struct VulkanBuffer : IBuffer {
    uint64_t gpu_address;
    
    public T Load<T>(uint byte_offset) {
        T* ptr = (T*)(gpu_address + byte_offset);
        return *ptr;
    }
}

public type_param TBuffer : IBuffer;

public struct GlobalData {
    public column_major float4x4 view;
    public column_major float4x4 projection;
}

public ParameterBlock<TBuffer>                 g_MaterialsRawData;
public StructuredBuffer<column_major float4x4> g_ModelMatrices;
public ConstantBuffer<GlobalData>              g_GlobalData;
