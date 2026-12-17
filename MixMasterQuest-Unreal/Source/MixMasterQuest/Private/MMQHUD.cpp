#include "MMQHUD.h"

#include "CanvasItem.h"
#include "Engine/Canvas.h"
#include "Engine/Texture2D.h"
#include "Engine/World.h"
#include "MMQGameMode.h"
#include "MMQView.h"

void AMMQHUD::DrawHUD()
{
	Super::DrawHUD();

	AMMQGameMode* GameMode = GetWorld() ? GetWorld()->GetAuthGameMode<AMMQGameMode>() : nullptr;
	if (!GameMode || !Canvas)
	{
		return;
	}

	const float ClipW = Canvas->ClipX;
	const float ClipH = Canvas->ClipY;
	const FMMQView View = FMMQView::Make(ClipW, ClipH);

	DrawRect(FLinearColor::Black, 0, 0, ClipW, ClipH);

	for (const MMQ::FDrawCmd& Cmd : GameMode->GetDrawList())
	{
		UTexture2D* Texture = GameMode->GetTexture(Cmd.Texture);
		if (!Texture || !Texture->GetResource())
		{
			continue;
		}
		const float X0 = View.PixelX(Cmd.X);
		const float Y0 = View.PixelY(Cmd.Y);
		const float X1 = View.PixelX(Cmd.X + Cmd.W);
		const float Y1 = View.PixelY(Cmd.Y + Cmd.H);

		FCanvasTileItem Item(FVector2D(X0, Y0), Texture->GetResource(), FVector2D(X1 - X0, Y1 - Y0), FLinearColor::White);
		Item.BlendMode = SE_BLEND_Translucent;
		if (Cmd.FlipX)
		{
			Item.UV0 = FVector2D(1.f, 0.f);
			Item.UV1 = FVector2D(0.f, 1.f);
		}
		Canvas->DrawItem(Item);
	}

	// Mask anything drawn outside the 800x600 screen.
	const float Left = View.PixelX(0), Right = View.PixelX(MMQ::ScreenW);
	const float Top = View.PixelY(0), Bottom = View.PixelY(MMQ::ScreenH);
	DrawRect(FLinearColor::Black, 0, 0, Left, ClipH);
	DrawRect(FLinearColor::Black, Right, 0, ClipW - Right, ClipH);
	DrawRect(FLinearColor::Black, Left, 0, Right - Left, Top);
	DrawRect(FLinearColor::Black, Left, Bottom, Right - Left, ClipH - Bottom);
}
