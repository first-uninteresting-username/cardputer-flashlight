{pkgs, ...}: {
  packages = with pkgs; [
    git
    # FHS-wrapped, so the prebuilt toolchains PlatformIO downloads run on NixOS.
    platformio
    # The desktop emulator draws its window with SDL2.
    pkg-config
    SDL2
    # Provides clangd, the C++ language server.
    clang-tools
    yaml-language-server
  ];

  scripts = {
    build = {
      description = "Build the firmware";
      exec = ''pio run -d "$DEVENV_ROOT" -e release "$@"'';
    };
    emu = {
      description = "Build and open the desktop emulator";
      exec = ''pio run -d "$DEVENV_ROOT" -e emulator -t exec "$@"'';
    };
    # clangd reads compile_commands.json. It describes the emulator build because
    # upstream clang does not fully support the device's Xtensa CPU.
    lsp-refresh = {
      description = "Regenerate compile_commands.json for clangd";
      exec = ''pio run -d "$DEVENV_ROOT" -e emulator -t compiledb "$@"'';
    };
  };

  git-hooks.hooks = {
    check-added-large-files.enable = true;
    check-merge-conflicts.enable = true;
    detect-private-keys.enable = true;
    # Patches need their exact whitespace: blank context lines are a single space.
    end-of-file-fixer = {
      enable = true;
      excludes = ["devenv.lock" "\\.patch$"];
    };
    trim-trailing-whitespace = {
      enable = true;
      excludes = ["\\.patch$"];
    };
    check-json.enable = true;
    check-yaml.enable = true;
    alejandra.enable = true;
    # No .clang-format file, so this uses the default LLVM style.
    clang-format = {
      enable = true;
      types_or = ["c" "c++"];
    };
  };
}
