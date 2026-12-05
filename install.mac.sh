#!/bin/bash
set -eE
trap 'echo "Installation failed at line $LINENO. Check the output above." >&2' ERR

if [ "$(uname -s)" != Darwin ]; then
    echo "This installer requires macOS."
    exit 1
fi

if ! xcode-select -p >/dev/null 2>&1; then
    xcode-select --install
    echo "Complete the Xcode Command Line Tools installation, then rerun this script."
    exit 0
fi

for brew_path in /opt/homebrew/bin/brew /usr/local/bin/brew; do
    if [ -x "$brew_path" ]; then
        eval "$("$brew_path" shellenv)"
        break
    fi
done

if ! command -v brew >/dev/null 2>&1; then
    /bin/bash -c "$(curl -fsSL https://raw.githubusercontent.com/Homebrew/install/HEAD/install.sh)"
    for brew_path in /opt/homebrew/bin/brew /usr/local/bin/brew; do
        if [ -x "$brew_path" ]; then
            eval "$("$brew_path" shellenv)"
            break
        fi
    done
fi

brew install git cmake pkg-config python
brew install --cask iterm2

mkdir -p "$HOME/.local/bin" "$HOME/.local/share"
python3 -m venv "$HOME/.local/share/sprout-python"
"$HOME/.local/share/sprout-python/bin/python" -m pip install Pillow
ln -sfn "$HOME/.local/share/sprout-python/bin/python" "$HOME/.local/bin/sprout-python"

case "${SHELL##*/}" in
    zsh) profile="$HOME/.zshrc" ;;
    bash) profile="$HOME/.bash_profile" ;;
    *) profile="" ;;
esac
path_line='export PATH="$HOME/.local/bin:$PATH"'
if [ -n "$profile" ]; then
    touch "$profile"
    if ! grep -Fxq "$path_line" "$profile"; then
        printf '\n%s\n' "$path_line" >> "$profile"
    fi
fi
export PATH="$HOME/.local/bin:$PATH"

engine="$HOME/SproutEngine"
if [ ! -e "$engine" ]; then
    git clone https://github.com/MrJkl561/SproutEngine.git "$engine"
fi
if [ ! -f "$engine/scripts/run-editor.sh" ] || ! git -C "$engine" rev-parse --is-inside-work-tree >/dev/null 2>&1; then
    echo "Invalid Sprout installation at $engine. Move it aside and rerun the installer." >&2
    exit 1
fi
cd "$engine"
chmod +x scripts/run-editor.sh

app="$HOME/Applications/Sprout Engine.app"
mkdir -p "$app/Contents/MacOS"
cat > "$app/Contents/Info.plist" <<'PLIST'
<?xml version="1.0" encoding="UTF-8"?>
<!DOCTYPE plist PUBLIC "-//Apple//DTD PLIST 1.0//EN" "http://www.apple.com/DTDs/PropertyList-1.0.dtd">
<plist version="1.0"><dict>
<key>CFBundleName</key><string>Sprout Engine</string>
<key>CFBundleIdentifier</key><string>local.sprout.engine</string>
<key>CFBundleExecutable</key><string>sprout</string>
<key>CFBundlePackageType</key><string>APPL</string>
<key>CFBundleVersion</key><string>1</string>
</dict></plist>
PLIST
cat > "$app/Contents/MacOS/sprout" <<'LAUNCH'
#!/bin/bash
export PATH="$HOME/.local/bin:/opt/homebrew/bin:/usr/local/bin:/usr/bin:/bin:/usr/sbin:/sbin:$PATH"
mkdir -p "$HOME/Library/Logs"
log="$HOME/Library/Logs/SproutEngine.log"
if ! (cd "$HOME/SproutEngine" && /bin/bash scripts/run-editor.sh) >> "$log" 2>&1; then
    /usr/bin/osascript -e 'display alert "Sprout Engine failed to start" message "See ~/Library/Logs/SproutEngine.log for details." as critical'
    exit 1
fi
LAUNCH
chmod +x "$app/Contents/MacOS/sprout"
plutil -lint "$app/Contents/Info.plist"
echo "Run game generators with sprout-python in a new terminal, or $HOME/.local/bin/sprout-python"
echo "Application: $app"
./scripts/run-editor.sh
