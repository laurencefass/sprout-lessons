#!/bin/bash
set -Ee
trap 'echo "Installation failed at line $LINENO" >&2' ERR

sudo apt update
sudo apt install -y \
    git curl build-essential cmake pkg-config \
    libasound2-dev libx11-dev libxext-dev libxrandr-dev \
    libxi-dev libxcursor-dev libxinerama-dev \
    libgl1-mesa-dev libglu1-mesa-dev libwayland-dev libxkbcommon-dev \
    python3 python3-pil desktop-file-utils terminator

cd "$HOME"

if [ ! -d SproutEngine ]; then
    git clone https://github.com/MrJkl561/SproutEngine.git
fi

if [ ! -f "$HOME/SproutEngine/scripts/run-editor.sh" ]; then
    echo "Invalid Sprout Engine installation: $HOME/SproutEngine" >&2
    exit 1
fi

mkdir -p "$HOME/.local/share/applications"
cd "$HOME/SproutEngine"
chmod +x scripts/run-editor.sh

cat > "$HOME/.local/share/applications/sprout.desktop" <<EOF
[Desktop Entry]
Name=Sprout Engine
GenericName=Game Development Engine
Exec=$HOME/SproutEngine/scripts/run-editor.sh
Path=$HOME/SproutEngine
Icon=applications-games
Terminal=false
Type=Application
Categories=Development;Game;
StartupNotify=true
EOF

chmod +x "$HOME/.local/share/applications/sprout.desktop"
update-desktop-database "$HOME/.local/share/applications"
./scripts/run-editor.sh
