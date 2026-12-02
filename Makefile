# create's Steward agent (docs/steward.md). The C++ tool itself builds with
# CMake through install.sh; nothing here needs sudo.

REPO        := $(abspath $(dir $(lastword $(MAKEFILE_LIST))))
UNITDIR     := $(HOME)/.config/systemd/user
STEWARD_ENV := $(HOME)/.config/create/steward.env

.PHONY: steward-install steward-status steward-restart steward-logs \
        steward-contract steward-icon-render steward-icon

# Fills @REPO@ into the unit, installs it for this user and starts it. With no
# key minted yet it runs and refuses every request.
steward-install:
	@mkdir -p $(UNITDIR)
	sed 's|@REPO@|$(REPO)|g' $(REPO)/share/create/systemd/create-steward.service \
		> $(UNITDIR)/create-steward.service
	systemctl --user daemon-reload
	systemctl --user enable --now create-steward.service

steward-status:
	@systemctl --user --no-pager status create-steward.service || true

steward-restart:
	systemctl --user restart create-steward.service

steward-logs:
	journalctl --user -u create-steward.service -n 50 --no-pager

# The card as JSON, nothing sent.
steward-contract:
	@$(REPO)/libexec/create-steward contract

steward-icon-render:
	rsvg-convert -w 512 -h 512 assets/steward-icon.svg -o assets/steward-icon.png

# The token stays in the shell: $$ defers expansion, @ stops make echoing.
steward-icon:
	@set -a; . $(STEWARD_ENV); set +a; \
	  [ -n "$$STEWARD_JWT" ] || { echo "no STEWARD_JWT in $(STEWARD_ENV): mint it first (docs/steward.md)"; exit 1; }; \
	  curl -sSf --max-time 30 -X PUT "$${STEWARD_URL:-https://steward.anoa-tuatara.ts.net}/api/notifications/icons/create" \
	    -H "Authorization: Bearer $$STEWARD_JWT" -H 'content-type: image/png' \
	    --data-binary @assets/steward-icon.png
