// Copyright © 2023-2025 aka CKPE team. All rights reserved.
// Contacts: <email:timencevaleksej@gmail.com>
// License: https://www.gnu.org/licenses/lgpl-3.0.html

#include <CKPE.Utils.h>
#include <CKPE.Detours.h>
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
			static std::uintptr_t pointer_WireframeDispatcher = 0;

			// Issue #104 (SF 1.16.244.0): opening Object Palette / SnapTemplate can toggle
			// wireframe (like F4) and deadlock Havok task queue. This wrapper logs hits so a
			// Windows hang dump can confirm the caller path.
			static std::uintptr_t HKWireframeDispatcher(void* a1, void* a2, void* a3, void* a4)
			{
				_MESSAGE("[Diag #104] Wireframe/command dispatcher hit a1=%p a2=%p a3=%p a4=%p", a1, a2, a3, a4);
				return fast_call<std::uintptr_t>(pointer_WireframeDispatcher, a1, a2, a3, a4);
			}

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
				// 1.16.244.0 RVAs (from RE): ToggleWireframe reg = 0x35A9B0 (ID 0x114),
				// callback thunk = 0x0EE882 -> dispatcher 0x1A5D0D0.
				// MainWindow: actionWireframe [rdi+0x230] @ 0x1BC9119, actionObject_Palette_Editing_Qt [rdi+0x908] @ 0x1BD0684.
				constexpr std::uintptr_t kWireframeDispatcherRva = 0x1A5D0D0;
				auto base = Common::Interface::GetSingleton()->GetApplication()->GetBase();
				pointer_WireframeDispatcher = Detours::DetourJump(base + kWireframeDispatcherRva,
					(std::uintptr_t)&HKWireframeDispatcher);

				_MESSAGE("[Diag #104] Starfield 1.16.244.0 wireframe-toggle diag hook installed (dispatcher RVA 0x%X, orig=%p).",
					(std::uint32_t)kWireframeDispatcherRva, (void*)pointer_WireframeDispatcher);
				_MESSAGE("[Diag #104] Repro: open Object Palette/SnapTemplate -> wireframe/F4 -> Havok task-queue freeze. Capture full dump on hang.");
				return pointer_WireframeDispatcher != 0;
			}
		}
	}
}
