#!/usr/bin/env bash
# Registones: get the latest version, build it, and copy the game to Windows.
#
# Run it from Fedora with:  ~/registones/update_game.sh
#
# mGBA runs much better from a normal Windows folder than straight out of
# \\wsl.localhost, so the game is copied to C:\Users\<you>\Registones\.
# Close the game in mGBA before running this, or Windows won't let it be replaced.

main() {
    set -e
    cd "$(dirname "$0")"

    git pull
    make -j"$(nproc)"

    local winhome dest
    winhome="$(cd /mnt/c && cmd.exe /c 'echo %USERPROFILE%' 2>/dev/null | tr -d '\r')"
    if [ -z "$winhome" ]; then
        echo "Couldn't find your Windows user folder. The game is at ~/registones/pokeemerald.gba"
        exit 1
    fi
    dest="$(wslpath "$winhome")/Registones"
    mkdir -p "$dest"

    if ! cp pokeemerald.gba "$dest/pokeemerald.gba"; then
        echo "Couldn't replace the game. Close it in mGBA and run this again."
        exit 1
    fi

    # Bring the save over the first time only. After that, the Windows save is the real one.
    if [ -f pokeemerald.sav ] && [ ! -f "$dest/pokeemerald.sav" ]; then
        cp pokeemerald.sav "$dest/pokeemerald.sav"
    fi

    echo
    echo "Done! In mGBA, open: $(wslpath -w "$dest/pokeemerald.gba")"
}

main "$@"
exit
