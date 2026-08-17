// Open Game Make For CFDC

#include "CFDCHUD.h"

void ACFDCHUD::DrawHUD()
{
	Super::DrawHUD();
	
	FVector2D ViewportSize;
	if (GEngine)
	{
		GEngine->GameViewport->GetViewportSize(ViewportSize);
		const FVector2D ViewportCenter(ViewportSize.X / 2.f, ViewportSize.Y / 2.f);

		// 扩散量 = 最大扩散(像素) * 当前扩散系数(由 CombatComponent 计算)
		const float SpreadScaled = CrosshairSpreadMax * HUDPackage.CrosshairsSpread;
		// 中心准星：无扩散，固定在屏幕中心
		if (HUDPackage.CrosshairsCenter)
		{
			FVector2D Spread(0.f, 0.f);
			DrawCrosshair(HUDPackage.CrosshairsCenter, ViewportCenter, Spread, HUDPackage.CrosshairsColor);
		}
		// 左准星：向左(负 X)偏移
		if (HUDPackage.CrosshairsLeft)
		{
			FVector2D Spread(-SpreadScaled, 0.f);
			DrawCrosshair(HUDPackage.CrosshairsLeft, ViewportCenter, Spread, HUDPackage.CrosshairsColor);
		}
		// 右准星：向右(正 X)偏移
		if (HUDPackage.CrosshairsRight)
		{
			FVector2D Spread(SpreadScaled, 0.f);
			DrawCrosshair(HUDPackage.CrosshairsRight, ViewportCenter, Spread, HUDPackage.CrosshairsColor);
		}
		// 上准星：向上(负 Y，屏幕 Y 轴向下为正)偏移
		if (HUDPackage.CrosshairsTop)
		{
			FVector2D Spread(0.f, -SpreadScaled);
			DrawCrosshair(HUDPackage.CrosshairsTop, ViewportCenter, Spread, HUDPackage.CrosshairsColor);
		}
		// 下准星：向下(正 Y)偏移
		if (HUDPackage.CrosshairsBottom)
		{
			FVector2D Spread(0.f, SpreadScaled);
			DrawCrosshair(HUDPackage.CrosshairsBottom, ViewportCenter, Spread, HUDPackage.CrosshairsColor);
		}
	}
}

void ACFDCHUD::BeginPlay()
{
	Super::BeginPlay();
}

void ACFDCHUD::DrawCrosshair(UTexture2D* Texture, FVector2D ViewportCenter, FVector2D Spread, FLinearColor CrosshairsColor)
{
	if (!Texture) return;

	// DrawTexture 的坐标是纹理左上角，因此减去半尺寸使其以 ViewportCenter 居中，再叠加扩散偏移
	const float TextureWidth = Texture->GetSizeX();
	const float TextureHeight = Texture->GetSizeY();
	const FVector2D TextureDrawPoint(
		ViewportCenter.X - (TextureWidth / 2.f) + Spread.X,
		ViewportCenter.Y - (TextureHeight / 2.f) + Spread.Y
	);
	DrawTexture(
		Texture,
		TextureDrawPoint.X,
		TextureDrawPoint.Y,
		TextureWidth,
		TextureHeight,
		0.f, // UV 起始 (左上)
		0.f,
		1.f, // UV 终点 (右下)，1:1 采样整张贴图
		1.f,
		HUDPackage.CrosshairsColor // 着色颜色，与纹理颜色相乘
	);
}
