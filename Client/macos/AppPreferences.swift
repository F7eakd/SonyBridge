import AppKit
import SwiftUI
import ServiceManagement

struct AppPreferences: View {
    @Environment(\.appTheme) private var theme
    @Environment(\.colorScheme) private var scheme
    @AppStorage("HideDockIcon") private var hideDock = false
    @State private var login = false
    @State private var needsApproval = false
    @State private var failure: String?

    private var palette: Palette { theme.palette(scheme) }

    var body: some View {
        VStack(alignment: .leading, spacing: 10) {
            SwitchRow("Hide Dock icon", isOn: Binding(get: { hideDock }, set: { hidden in
                failure = nil
                guard MenuBarController.applyDockPreference(hidden) else {
                    failure = "macOS couldn’t change the Dock icon."
                    return
                }
                hideDock = hidden
            })) { Text("Hide Dock icon") }
            if #available(macOS 13, *) {
                SwitchRow("Open at login", isOn: Binding(get: { login }, set: { enabled in
                    failure = nil
                    let service = SMAppService.mainApp
                    do {
                        if enabled { try service.register() }
                        else { try service.unregister() }
                    } catch { failure = error.localizedDescription }
                    refresh()
                })) { Text("Open at login") }
                if needsApproval {
                    Button("Allow in Login Items…") { SMAppService.openSystemSettingsLoginItems() }
                        .buttonStyle(.link)
                }
            }
            if let failure = failure {
                Text(failure).font(.caption).foregroundColor(palette.danger).fixedSize(horizontal:false, vertical:true)
            }
        }
        .font(.system(size: 13, weight: .medium))
        .foregroundColor(palette.primary)
        .onAppear { refresh() }
        .onReceive(NotificationCenter.default.publisher(for: NSApplication.didBecomeActiveNotification)) { _ in refresh() }
    }

    private func refresh() {
        if #available(macOS 13, *) {
            let status = SMAppService.mainApp.status
            needsApproval = status == .requiresApproval
            login = status == .enabled || needsApproval
        }
    }
}
