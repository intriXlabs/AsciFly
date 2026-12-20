#!/usr/bin/env bash
#
# install.sh - Compile demoCodes/main.cpp and install binary as "ascifly"
# Installs to $PATH/intrixlabs/ascifly and creates alias
#

set -euo pipefail

# ---------- Configuration ----------
BIN_NAME="ascifly"
BASE_DIR="${PATH_DIR:-/usr/local/bin}"
INSTALL_DIR="${BASE_DIR}/intrixlabs"
SRC_FILE="demoCodes/main.cpp"
# -----------------------------------

RED='\033[0;31m'; GREEN='\033[0;32m'; YELLOW='\033[1;33m'; NC='\033[0m'
log_info()  { echo -e "${GREEN}[INFO]${NC} $*"; }
log_warn()  { echo -e "${YELLOW}[WARN]${NC} $*"; }
log_error() { echo -e "${RED}[ERROR]${NC} $*" >&2; }

# ---------- Pre-flight ----------
if [[ ! -f "${SRC_FILE}" ]]; then
    log_error "Source file '${SRC_FILE}' not found. Run from repo root."
    exit 1
fi

if ! command -v g++ >/dev/null 2>&1; then
    log_error "g++ not found. Install with: sudo apt install g++"
    exit 1
fi

# ---------- Compile ----------
log_info "Compiling ${SRC_FILE}..."
TMP_BIN="$(mktemp /tmp/${BIN_NAME}.XXXXXX)"
trap 'rm -f "${TMP_BIN}"' EXIT

g++ -O2 -Wall -Wextra -std=c++17 "${SRC_FILE}" -o "${TMP_BIN}"
chmod 755 "${TMP_BIN}"
log_info "Compilation successful."

# ---------- Install ----------
# Decide whether we need sudo based on the BASE_DIR's writability.
SUDO=""
if [[ ! -w "${BASE_DIR}" ]]; then
    SUDO="sudo"
    log_info "Elevated permissions required for ${BASE_DIR}"
fi

log_info "Installing to ${INSTALL_DIR}..."
${SUDO} mkdir -p "${INSTALL_DIR}"
${SUDO} install -m 755 "${TMP_BIN}" "${INSTALL_DIR}/${BIN_NAME}"

log_info "Binary installed at: ${INSTALL_DIR}/${BIN_NAME}"

# ---------- Alias ----------
ALIAS_LINE="alias ${BIN_NAME}='${INSTALL_DIR}/${BIN_NAME}'"

add_alias() {
    local rcfile="$1"
    [[ -f "$rcfile" ]] || return 0
    if grep -qxF "${ALIAS_LINE}" "$rcfile" 2>/dev/null; then
        log_info "Alias already in ${rcfile}"
    else
        {
            echo ""
            echo "# Added by ascifly install.sh"
            echo "${ALIAS_LINE}"
        } >> "$rcfile"
        log_info "Alias added to ${rcfile}"
    fi
}

add_alias "${HOME}/.bashrc"
add_alias "${HOME}/.zshrc"

# ---------- Done ----------
log_info "Installation complete!"
log_info "Run: source ~/.bashrc && ${BIN_NAME}"