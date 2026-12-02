from pathlib import Path
import shutil, sys, subprocess, plistlib
ROOT = Path('build')
DEST = Path('dist-modules')
DEST.mkdir(exist_ok=True)
MODULES = {'DiagnosticGMPI16': 'Diagnostic', 'PhaseRotatorFIRGMPI16': 'PhaseRotatorFIR', 'PhaseRotatorFIR90GMPI16': 'PhaseRotatorFIR90', 'PhaseRotatorZeroLatencyGMPI16': 'PhaseRotatorZeroLatency', 'StrongestHarmonicEQGMPI16': 'StrongestHarmonicEQ', 'SubOctaverGMPI16': 'SubOctaver', 'AdvancedPresetBrowserNativeGui16': 'NativeGui16/AdvancedPresetBrowser16', 'ModernDropdownNativeGui16': 'NativeGui16/ModernDropdown16', 'GuiDiagnosticNative16': 'NativeGui16/Diagnostic'}
for name, folder in MODULES.items():
    candidates = list((ROOT / folder).rglob(name + '.gmpi'))
    candidates = [p for p in candidates if p.is_file()] if sys.platform == 'win32' else [p for p in candidates if p.is_dir()]
    if len(candidates) != 1:
        raise RuntimeError(f'{name}: expected one artifact, got {candidates}')
    src = candidates[0]
    if sys.platform == 'darwin':
        with (src / 'Contents/Info.plist').open('rb') as f:
            info = plistlib.load(f)
        binary = src / 'Contents/MacOS' / info['CFBundleExecutable']
        arch = subprocess.check_output(['lipo','-archs',str(binary)],text=True).split()
        if not {'x86_64','arm64'}.issubset(arch):
            raise RuntimeError(f'{name}: missing architectures: {arch}')
        shutil.copytree(src, DEST / src.name, symlinks=True)
    else:
        shutil.copy2(src, DEST / src.name)
    print(src, '->', DEST / src.name)
