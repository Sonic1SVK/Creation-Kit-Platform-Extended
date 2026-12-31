// Copyright © 2023-2025 aka CKPE team. All rights reserved.
// Contacts: <email:timencevaleksej@gmail.com>
// License: https://www.gnu.org/licenses/lgpl-3.0.html

#include <CKPE.Application.h>
#include <CKPE.Common.Interface.h>
#include <CKPE.Common.LogWindow.h>
#include <CKPE.Starfield.VersionLists.h>
#include <Patches/CKPE.Starfield.Patch.WireframeToggleDiag.h>

namespace CKPE
{
	namespace Starfield
	{
		namespace Patch
		{
			WireframeToggleDiag::WireframeToggleDiag() : Common::Patch()
			{
				SetName("Wireframe Toggle Diag (Issue #104)");
			}

			bool WireframeToggleDiag::HasOption() const noexcept(true)
			{
				return false;
			}

			const char* WireframeToggleDiag::GetOptionName() const noexcept(true)
			{
				return nullptr;
			}

			bool WireframeToggleDiag::HasDependencies() const noexcept(true)
			{
				return false;
			}

			std::vector<std::string> WireframeToggleDiag::GetDependencies() const noexcept(true)
			{
				return {};
			}

			bool WireframeToggleDiag::DoQuery() const noexcept(true)
			{
				return VersionLists::GetEditorVersion() == VersionLists::EDITOR_STARFIELD_1_16_244_0;
			}

			bool WireframeToggleDiag::DoActive(Common::RelocatorDB::PatchDB* /*db*/) noexcept(true)
			{
				// Diagnostic only (no detour): issue #104
				// Repro: open Object Palette or SnapTemplate window -> render switches to wireframe (like F4)
				//        -> Havok task queue deadlock/freeze.
				// 1.16.244.0 RVAs (from RE): ToggleWireframe command reg = 0x35A9B0 (ID 0x114),
				//   callback thunk = 0x0EE882 -> dispatcher 0x1A5D0D0.
				//   MainWindow actions: actionWireframe [rdi+0x230] @ 0x1BC9119, actionObject_Palette_Editing_Qt [rdi+0x908] @ 0x1BD0684.
				// Capture: reproduce with ProcDump/full dump on hang to map actual caller to these RVAs.
				_MESSAGE("[Diag #104] Starfield 1.16.244.0 wireframe-toggle diag active (no hook).");
				_MESSAGE("[Diag #104] RVAs: reg=0x35A9B0 thunk=0x0EE882->0x1A5D0D0 actionWireframe=0x1BC9119 actionObjectPaletteQt=0x1BD0684");
				_MESSAGE("[Diag #104] Repro: open Object Palette/SnapTemplate -> wireframe/F4 -> Havok task-queue freeze. Capture full dump on hang.");
				return true;
			}
		}
	}
}
