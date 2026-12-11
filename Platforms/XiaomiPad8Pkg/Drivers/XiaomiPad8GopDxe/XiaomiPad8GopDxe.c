/** @file
  Simple framebuffer GOP driver for the Xiaomi Pad 8.

  @copyright
  SPDX-License-Identifier: BSD-2-Clause-Patent
**/
#include <Uefi.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiLib.h>
#include <Library/DebugLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/PcdLib.h>
#include <Protocol/GraphicsOutput.h>
#include <XiaomiPad8.h>

STATIC EFI_GRAPHICS_OUTPUT_MODE_INFORMATION  mModeInfo;
STATIC EFI_GRAPHICS_OUTPUT_PROTOCOL_MODE     mMode;
STATIC EFI_GRAPHICS_OUTPUT_PROTOCOL          mGop;

STATIC
EFI_STATUS
EFIAPI
GopQueryMode (
  IN  EFI_GRAPHICS_OUTPUT_PROTOCOL         *This,
  IN  UINT32                               ModeNumber,
  OUT UINTN                                *SizeOfInfo,
  OUT EFI_GRAPHICS_OUTPUT_MODE_INFORMATION **Info
  )
{
  if (SizeOfInfo == NULL || Info == NULL) {
    return EFI_INVALID_PARAMETER;
  }
  if (ModeNumber != 0) {
    return EFI_INVALID_PARAMETER;
  }
  *Info = AllocateCopyPool (sizeof (mModeInfo), &mModeInfo);
  if (*Info == NULL) {
    return EFI_OUT_OF_RESOURCES;
  }
  *SizeOfInfo = sizeof (mModeInfo);
  return EFI_SUCCESS;
}

STATIC
EFI_STATUS
EFIAPI
GopSetMode (
  IN EFI_GRAPHICS_OUTPUT_PROTOCOL  *This,
  IN UINT32                        ModeNumber
  )
{
  if (ModeNumber != 0) {
    return EFI_UNSUPPORTED;
  }
  return EFI_SUCCESS;
}

STATIC
UINT32 *
PixelAddr (
  IN UINTN  X,
  IN UINTN  Y
  )
{
  return (UINT32 *)((UINTN)mMode.FrameBufferBase) + Y * mModeInfo.PixelsPerScanLine + X;
}

// PixelBlueGreenRedReserved8BitPerColor: byte order in memory is B, G, R, X.
STATIC
UINT32
PackPixel (
  IN CONST EFI_GRAPHICS_OUTPUT_BLT_PIXEL  *P
  )
{
  return ((UINT32)P->Blue) | ((UINT32)P->Green << 8) | ((UINT32)P->Red << 16);
}

STATIC
VOID
UnpackPixel (
  IN  UINT32                          V,
  OUT EFI_GRAPHICS_OUTPUT_BLT_PIXEL   *P
  )
{
  P->Blue     = (UINT8)V;
  P->Green    = (UINT8)(V >> 8);
  P->Red      = (UINT8)(V >> 16);
  P->Reserved = 0;
}

STATIC
EFI_STATUS
EFIAPI
GopBlt (
  IN  EFI_GRAPHICS_OUTPUT_PROTOCOL       *This,
  IN  EFI_GRAPHICS_OUTPUT_BLT_PIXEL      *BltBuffer   OPTIONAL,
  IN  EFI_GRAPHICS_OUTPUT_BLT_OPERATION  BltOperation,
  IN  UINTN                              SourceX,
  IN  UINTN                              SourceY,
  IN  UINTN                              DestinationX,
  IN  UINTN                              DestinationY,
  IN  UINTN                              Width,
  IN  UINTN                              Height,
  IN  UINTN                              Delta        OPTIONAL
  )
{
  UINTN   Row;
  UINTN   Col;
  UINTN   Hres;
  UINTN   Vres;
  UINT32  Packed;

  Hres = mModeInfo.HorizontalResolution;
  Vres = mModeInfo.VerticalResolution;

  if ((BltOperation >= EfiGraphicsOutputBltOperationMax) ||
      ((BltOperation != EfiBltVideoToVideo) && (BltBuffer == NULL))) {
    return EFI_INVALID_PARAMETER;
  }
  if ((Width == 0) || (Height == 0)) {
    return EFI_INVALID_PARAMETER;
  }

  switch (BltOperation) {
    case EfiBltVideoFill:
      if ((DestinationX + Width > Hres) || (DestinationY + Height > Vres)) {
        return EFI_INVALID_PARAMETER;
      }
      Packed = PackPixel (BltBuffer);
      for (Row = 0; Row < Height; Row++) {
        UINT32  *Line = PixelAddr (DestinationX, DestinationY + Row);
        for (Col = 0; Col < Width; Col++) {
          Line[Col] = Packed;
        }
      }
      break;

    case EfiBltVideoToBltBuffer:
      if ((SourceX + Width > Hres) || (SourceY + Height > Vres)) {
        return EFI_INVALID_PARAMETER;
      }
      if (Delta == 0) {
        Delta = Width * sizeof (EFI_GRAPHICS_OUTPUT_BLT_PIXEL);
      }
      for (Row = 0; Row < Height; Row++) {
        UINT32                         *Src = PixelAddr (SourceX, SourceY + Row);
        EFI_GRAPHICS_OUTPUT_BLT_PIXEL  *Dst = (EFI_GRAPHICS_OUTPUT_BLT_PIXEL *)((UINT8 *)BltBuffer + (DestinationY + Row) * Delta) + DestinationX;
        for (Col = 0; Col < Width; Col++) {
          UnpackPixel (Src[Col], &Dst[Col]);
        }
      }
      break;

    case EfiBltBufferToVideo:
      if ((DestinationX + Width > Hres) || (DestinationY + Height > Vres)) {
        return EFI_INVALID_PARAMETER;
      }
      if (Delta == 0) {
        Delta = Width * sizeof (EFI_GRAPHICS_OUTPUT_BLT_PIXEL);
      }
      for (Row = 0; Row < Height; Row++) {
        EFI_GRAPHICS_OUTPUT_BLT_PIXEL  *Src = (EFI_GRAPHICS_OUTPUT_BLT_PIXEL *)((UINT8 *)BltBuffer + (SourceY + Row) * Delta) + SourceX;
        UINT32                         *Dst = PixelAddr (DestinationX, DestinationY + Row);
        for (Col = 0; Col < Width; Col++) {
          Dst[Col] = PackPixel (&Src[Col]);
        }
      }
      break;

    case EfiBltVideoToVideo:
      if ((SourceX + Width > Hres) || (SourceY + Height > Vres) ||
          (DestinationX + Width > Hres) || (DestinationY + Height > Vres)) {
        return EFI_INVALID_PARAMETER;
      }
      if (DestinationY <= SourceY) {
        for (Row = 0; Row < Height; Row++) {
          CopyMem (PixelAddr (DestinationX, DestinationY + Row), PixelAddr (SourceX, SourceY + Row), Width * sizeof (UINT32));
        }
      } else {
        for (Row = Height; Row > 0; Row--) {
          CopyMem (PixelAddr (DestinationX, DestinationY + Row - 1), PixelAddr (SourceX, SourceY + Row - 1), Width * sizeof (UINT32));
        }
      }
      break;

    default:
      return EFI_INVALID_PARAMETER;
  }

  return EFI_SUCCESS;
}

EFI_STATUS
EFIAPI
XiaomiPad8GopDxeEntry (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  )
{
  EFI_STATUS  Status;
  UINT64      FbBase;
  UINT32      FbStride;
  UINT64      FbSize;
  UINT32      FbWidth;
  UINT32      FbHeight;

  DEBUG ((DEBUG_INFO, "XiaomiPad8GopDxe: enter\n"));

  FbBase   = PcdGet64 (PcdSm8735FbBase);
  FbStride = PcdGet32 (PcdSm8735FbStride);
  FbWidth  = PcdGet32 (PcdSm8735FbWidth);
  FbHeight = PcdGet32 (PcdSm8735FbHeight);

  if (FbBase == 0 || FbWidth == 0 || FbHeight == 0) {
    DEBUG ((DEBUG_ERROR, "XiaomiPad8GopDxe: framebuffer not described yet (TODO)\n"));
    return EFI_NOT_FOUND;
  }
  FbSize = (UINT64)FbStride * FbHeight;

  ZeroMem (&mModeInfo, sizeof (mModeInfo));
  mModeInfo.Version              = 0;
  mModeInfo.HorizontalResolution = FbWidth;
  mModeInfo.VerticalResolution   = FbHeight;
  mModeInfo.PixelFormat          = PixelBlueGreenRedReserved8BitPerColor;
  mModeInfo.PixelsPerScanLine    = FbStride / 4;

  mMode.MaxMode         = 1;
  mMode.Mode            = 0;
  mMode.Info            = &mModeInfo;
  mMode.SizeOfInfo      = sizeof (mModeInfo);
  mMode.FrameBufferBase = (EFI_PHYSICAL_ADDRESS)FbBase;
  mMode.FrameBufferSize = FbSize;

  mGop.Mode         = &mMode;
  mGop.QueryMode    = GopQueryMode;
  mGop.SetMode      = GopSetMode;
  mGop.Blt          = GopBlt;

  Status = gBS->InstallMultipleProtocolInterfaces (
                  &ImageHandle,
                  &gEfiGraphicsOutputProtocolGuid, &mGop,
                  NULL
                  );
  if (EFI_ERROR (Status)) {
    DEBUG ((DEBUG_ERROR, "XiaomiPad8GopDxe: install failed: %r\n", Status));
    return Status;
  }
  DEBUG ((DEBUG_INFO, "XiaomiPad8GopDxe: framebuffer at 0x%lx (%ux%u)\n",
          FbBase, FbWidth, FbHeight));
  return EFI_SUCCESS;
}
