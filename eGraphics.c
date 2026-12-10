#include <windows.h>
#include <d3d12.h>
#include <dxgi1_6.h>
#include "eDebug.h"
#include "ePrint.h"
#include "eGraphics.h"
#include "eVRAM.h"

__declspec(dllexport) const UINT D3D12SDKVersion = D3D12_SDK_VERSION;

__declspec(dllexport) const char *D3D12SDKPath = (const char *)u8".\\D3D12\\";
#define MAX_BUFFERS 2

static IDXGIAdapter4 *Adapter;
static IDXGIOutput6 *Output;
static ID3D12Device17 *Device;
static IDXGISwapChain4 *SwapChain;
static ID3D12CommandQueue1 *Queue;
static ID3D12Resource3 *Resources[MAX_BUFFERS];
static ID3D12DescriptorHeap *RTV, *DSV, *SRV;
static D3D12_CPU_DESCRIPTOR_HANDLE c_hRTV, c_hDSV;
static D3D12_GPU_DESCRIPTOR_HANDLE g_hSRV;
static UINT g_hSRV_Increment, c_hRTV_Increment;


static DXGI_FORMAT ToDXGI_FORMAT(ENGINE_GRAPHICS_COLOUR_FORMAT Format) {
	switch (Format) {
		case ENGINE_GRAPHICS_COLOUR_FORMAT_RGBA8888_UNORM:
			return DXGI_FORMAT_R8G8B8A8_UNORM;
		default:
			return DXGI_FORMAT_UNKNOWN;
	}
}

void ENGINE_GraphicsInitialise(const ENGINE_GRAPHICS_CONFIGURATION *Config) {
	HRESULT hr;
	{
		IDXGIFactory6 *Factory;
		hr = CreateDXGIFactory2(0, &IID_IDXGIFactory6, (void **)&Factory);
		ENGINE_ASSERT(SUCCEEDED(hr));
		hr = Factory->lpVtbl->EnumAdapterByGpuPreference(
			Factory, 0, DXGI_GPU_PREFERENCE_HIGH_PERFORMANCE,
			&IID_IDXGIAdapter4, (void **)&Adapter);
		ENGINE_ASSERT(SUCCEEDED(hr));
		{
			DXGI_ADAPTER_DESC3 Desc = {0};
			hr = Adapter->lpVtbl->GetDesc3(Adapter, &Desc);
			ENGINE_ASSERT(SUCCEEDED(hr));
			ENGINE_Print("GPU: [%ls]\n", Desc.Description);
		}
		hr = D3D12CreateDevice((IUnknown *)Adapter, D3D_FEATURE_LEVEL_12_2,
							   &IID_ID3D12Device17, (void **)&Device);
		ENGINE_ASSERT(SUCCEEDED(hr));
		{

			D3D12_COMMAND_QUEUE_DESC desc = {0};
			desc.Flags = D3D12_COMMAND_QUEUE_FLAG_DISABLE_GPU_TIMEOUT;
			desc.Type = D3D12_COMMAND_LIST_TYPE_DIRECT;
			desc.Priority = D3D12_COMMAND_QUEUE_PRIORITY_HIGH;
			hr = Device->lpVtbl->CreateCommandQueue(
				Device, &desc, &IID_ID3D12CommandQueue1, (void **)&Queue);
			ENGINE_ASSERT(SUCCEEDED(hr));

		}
		{
			DXGI_SWAP_CHAIN_DESC1 Desc = {0};
			Desc.Width = Config->Width;
			Desc.Height = Config->Height;
			Desc.Format = ToDXGI_FORMAT(Config->ColourFormat);
			Desc.SampleDesc.Count = 1;
			Desc.BufferUsage =
				DXGI_USAGE_RENDER_TARGET_OUTPUT | DXGI_USAGE_SHADER_INPUT;
			ENGINE_ASSERT(Config->BufferCount == MAX_BUFFERS);
			Desc.BufferCount = Config->BufferCount;
			Desc.Scaling = DXGI_SCALING_NONE;
			Desc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;
			Desc.AlphaMode = DXGI_ALPHA_MODE_IGNORE;
			Desc.Flags = DXGI_SWAP_CHAIN_FLAG_ALLOW_TEARING;
			{
				IDXGISwapChain1 *s;
				hr = Factory->lpVtbl->CreateSwapChainForHwnd(Factory, (IUnknown *)Queue, Config->Window,
											&Desc, nullptr, nullptr, &s);
				ENGINE_ASSERT(SUCCEEDED(hr));
				hr = s->lpVtbl->QueryInterface(s, &IID_IDXGISwapChain4,
											   (void **)&SwapChain);
				ENGINE_ASSERT(SUCCEEDED(hr));
				s->lpVtbl->Release(s);
			}
			IDXGIOutput *o;
			hr = SwapChain->lpVtbl->GetContainingOutput(SwapChain, &o);
			ENGINE_ASSERT(SUCCEEDED(hr));
			hr = o->lpVtbl->QueryInterface(o, &IID_IDXGIOutput6,
										   (void **)&Output);
			ENGINE_ASSERT(SUCCEEDED(hr));
			o->lpVtbl->Release(o);

		}
		Factory->lpVtbl->Release(Factory);
	}
	hr = SwapChain->lpVtbl->GetBuffer(SwapChain, 0, &IID_ID3D12Resource3,
								 (void **)&Resources[0]);
	ENGINE_ASSERT(SUCCEEDED(hr));
	hr = SwapChain->lpVtbl->GetBuffer(SwapChain, 1, &IID_ID3D12Resource3,
									  (void **)&Resources[1]);
	ENGINE_ASSERT(SUCCEEDED(hr));
	{
		D3D12_DESCRIPTOR_HEAP_DESC desc = {0};
		desc.NumDescriptors = 2;
		desc.Type = D3D12_DESCRIPTOR_HEAP_TYPE_RTV;
		hr = Device->lpVtbl->CreateDescriptorHeap(
			Device, &desc, &IID_ID3D12DescriptorHeap, (void **)&RTV);
		ENGINE_ASSERT(SUCCEEDED(hr));
		desc.NumDescriptors = 1;
		desc.Type = D3D12_DESCRIPTOR_HEAP_TYPE_DSV;
		hr = Device->lpVtbl->CreateDescriptorHeap(
			Device, &desc, &IID_ID3D12DescriptorHeap, (void **)&DSV);
		ENGINE_ASSERT(SUCCEEDED(hr));
		desc.NumDescriptors = 8;
		desc.Type = D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV;
		desc.Flags = D3D12_DESCRIPTOR_HEAP_FLAG_SHADER_VISIBLE;
		hr = Device->lpVtbl->CreateDescriptorHeap(
			Device, &desc, &IID_ID3D12DescriptorHeap, (void **)&SRV);
		ENGINE_ASSERT(SUCCEEDED(hr));
	}
	RTV->lpVtbl->GetCPUDescriptorHandleForHeapStart(RTV, &c_hRTV);
	DSV->lpVtbl->GetCPUDescriptorHandleForHeapStart(DSV, &c_hDSV);
	SRV->lpVtbl->GetGPUDescriptorHandleForHeapStart(SRV, &g_hSRV);
	c_hRTV_Increment = Device->lpVtbl->GetDescriptorHandleIncrementSize(
		Device, D3D12_DESCRIPTOR_HEAP_TYPE_RTV);
	g_hSRV_Increment = Device->lpVtbl->GetDescriptorHandleIncrementSize(
		Device, D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV);
	hr = Device->lpVtbl->TryCreateRenderTargetView(Device, (ID3D12Resource *)Resources[0],
												   nullptr, c_hRTV);
	ENGINE_ASSERT(SUCCEEDED(hr));
		hr = Device->lpVtbl->TryCreateRenderTargetView(
			Device, (ID3D12Resource *)Resources[1], nullptr,
			(D3D12_CPU_DESCRIPTOR_HANDLE){c_hRTV.ptr + c_hRTV_Increment});
		ENGINE_ASSERT(SUCCEEDED(hr));
}

void ENGINE_GraphicsSwapBuffers() {
	SwapChain->lpVtbl->Present(SwapChain, 0, DXGI_PRESENT_ALLOW_TEARING);
}
void ENGINE_GraphicsVBLANK() { Output->lpVtbl->WaitForVBlank(Output); }
