#include "GlobalShader.h"
#include "ShaderParameterMacros.h"
#include "ShaderParameterStruct.h"

// 声明 Shader 类
class FMyTestCS : public FGlobalShader
{
	DECLARE_GLOBAL_SHADER(FMyTestCS);
	SHADER_USE_PARAMETER_STRUCT(FMyTestCS, FGlobalShader);

	// 定义参数布局（要和 .usf 里的名字对应）
	BEGIN_SHADER_PARAMETER_STRUCT(FParameters, )
		SHADER_PARAMETER_SRV(StructuredBuffer<float>, InputBuffer)
		SHADER_PARAMETER_UAV(RWStructuredBuffer<float>, OutputBuffer)
	END_SHADER_PARAMETER_STRUCT()

	static bool ShouldCompilePermutation(const FGlobalShaderPermutationParameters& Parameters)
	{
		return IsFeatureLevelSupported(Parameters.Platform, ERHIFeatureLevel::SM5);
	}
};

// 绑定 C++ 类与 .usf 文件
IMPLEMENT_GLOBAL_SHADER(FMyTestCS, "/Plugin/Tutorial_Shader/MyTestComputeShader.usf", "MainCS", SF_Compute);