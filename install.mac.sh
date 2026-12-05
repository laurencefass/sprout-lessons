#!/bin/bash
set -e

if [ "$(uname -s)" != Darwin ]; then
    echo "This installer requires macOS."
    exit 1
fi

if ! xcode-select -p >/dev/null 2>&1; then
    xcode-select --install
    echo "Complete the Xcode Command Line Tools installation, then rerun this script."
    exit 0
fi

if ! command -v brew >/dev/null 2>&1; then
    for brew_path in /opt/homebrew/bin/brew /usr/local/bin/brew; do
        if [ -x "$brew_path" ]; then
            eval "$("$brew_path" shellenv)"
            break
        fi
    done
fi

if ! command -v brew >/dev/null 2>&1; then
    /bin/bash -c "$(curl -fsSL https://raw.githubusercontent.com/Homebrew/install/HEAD/install.sh)"
    if [ -x /opt/homebrew/bin/brew ]; then
        eval "$(/opt/homebrew/bin/brew shellenv)"
    else
        eval "$(/usr/local/bin/brew shellenv)"
    fi
fi

brew install git cmake pkg-config python
brew install --cask iterm2

mkdir -p "$HOME/SproutProjects" "$HOME/.local/bin"
python3 -m venv "$HOME/.local/share/sprout-python"
"$HOME/.local/share/sprout-python/bin/python" -m pip install Pillow

if [ ! -d "$HOME/SproutEngine" ]; then
    git clone https://github.com/MrJkl561/SproutEngine.git "$HOME/SproutEngine"
fi

cd "$HOME/SproutEngine"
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
export PATH="/opt/homebrew/bin:/usr/local/bin:/usr/bin:/bin:/usr/sbin:/sbin:$PATH"
cd "$HOME/SproutEngine" || exit 1
mkdir -p "$HOME/Library/Logs"
exec /bin/bash scripts/run-editor.sh >> "$HOME/Library/Logs/SproutEngine.log" 2>&1
LAUNCH
chmod +x "$app/Contents/MacOS/sprout"
ln -sfn "$HOME/.local/share/sprout-python/bin/python" "$HOME/.local/bin/sprout-python"
echo "Run game generators with $HOME/.local/bin/sprout-python"
./scripts/run-editor.sh
