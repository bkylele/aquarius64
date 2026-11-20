{
  description = "Aquarius 1.0 BAM to LLVM proof of concept";
  inputs.nixpkgs.url = "github:NixOS/nixpkgs/nixos-unstable";
  outputs = { self, nixpkgs }:
    let
      system = "x86_64-linux";
      pkgs = nixpkgs.legacyPackages.${system};
    in {
      checks.${system} = {
      runtime-native = pkgs.runCommand "aquarius-runtime-native" {
        nativeBuildInputs = [ pkgs.swi-prolog pkgs.llvmPackages_23.clang ];
      } ''
        cd ${self}
        swipl --traditional -q -s tests/llvm_suite/test_library.pl -g run_tests -t halt
        bash tests/llvm_suite/runtime.sh
        touch $out
      '';
      library-link = pkgs.runCommand "aquarius-library-link" {
        nativeBuildInputs = [ pkgs.swi-prolog pkgs.llvmPackages_23.clang ];
      } ''
        cd ${self}
        swipl --traditional -q -s tests/llvm_suite/test_link.pl -g run_tests -t halt
        bash tests/llvm_suite/link.sh
        touch $out
      '';
      stage2-mips = pkgs.runCommand "aquarius-stage2-mips" {
        nativeBuildInputs = [ pkgs.swi-prolog pkgs.gcc pkgs.gzip ];
      } ''
        cd ${self}
        bash aquarius64/stage2.sh
        touch $out
      '';
      constant-folding = pkgs.runCommand "aquarius-constant-folding" {
        nativeBuildInputs = [ pkgs.swi-prolog pkgs.gcc pkgs.llvmPackages_23.clang ];
      } ''
        cd ${self}
        bash aquarius64/folding_test.sh
        touch $out
      '';
      runtime-arena = pkgs.runCommand "aquarius-runtime-arena" {
        nativeBuildInputs = [ pkgs.llvmPackages_23.clang ];
      } ''
        cd ${self}
        bash tests/llvm_suite/arena.sh
        touch $out
      '';
      original-sources = pkgs.runCommand "aquarius-original-sources" {
        nativeBuildInputs = [ pkgs.python3 ];
      } ''
        cd ${self}
        python3 tools/check_sources.py
        touch $out
      '';
      appendix-c = pkgs.runCommand "aquarius-appendix-c" {
        nativeBuildInputs = [ pkgs.swi-prolog ];
      } ''
        cd ${self}
        swipl --traditional -q -s tests/llvm_suite/reference/test_reference.pl -g run_tests -t halt
        touch $out
      '';
      llvm-instructions = pkgs.runCommand "aquarius-llvm-instructions" {
        nativeBuildInputs = [ pkgs.swi-prolog pkgs.llvmPackages_23.clang ];
      } ''
        cd ${self}
        bash tests/llvm_suite/instructions.sh
        touch $out
      '';
      llvm-control = pkgs.runCommand "aquarius-llvm-control" {
        nativeBuildInputs = [ pkgs.swi-prolog pkgs.llvmPackages_23.clang ];
      } ''
        cd ${self}
        swipl --traditional -q -s tests/llvm_suite/test_control.pl -g run_tests -t halt
        bash tests/llvm_suite/control_stress.sh
        touch $out
      '';
      };
      devShells.${system}.default = pkgs.mkShell {
        packages = [
          pkgs.swi-prolog pkgs.poppler-utils pkgs.python3 pkgs.ghostscript
          pkgs.llvmPackages_23.clang pkgs.llvmPackages_23.llvm pkgs.gnumake
        ];
      };
    };
}
