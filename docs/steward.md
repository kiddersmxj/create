# The Steward card

`libexec/create-steward` puts a Create card in Steward with one button, **New
project**. It runs `create` on mxj-arch-2 to make a blank project in `~/devel`
or another folder in the home folder, and can open a Claude session in it.

## Identity

| Thing | Value |
|---|---|
| hostId | `create` |
| service id | `create.projects` |
| name | `Create` |
| notification source | `create` |
| notification avatar | `create` (registry name, uploaded with `make steward-icon`) |
| env file | `~/.config/create/steward.env`, mode 600 |
| history | `~/.local/state/create/steward-history.json`, last 10 runs |
| listens on | `127.0.0.1:8813` only |
| fleet address | `https://create.anoa-tuatara.ts.net`, roster service `create` (`.roster`), `reached_by: mxj-usvr-0` |
| unit | `create-steward.service`, a systemd user unit |

The env file holds `STEWARD_AGENT_KEY` and `STEWARD_JWT`, both written by
Steward's own mint scripts (below), never by hand. Optional lines:
`STEWARD_URL` (default `https://steward.anoa-tuatara.ts.net`),
`STEWARD_CALLBACK_URL` (default the fleet address above) and
`STEWARD_REPORT_INTERVAL_MIN` (default 5). The agent reads the file itself on
every use, so a newly minted key needs no restart, and the unit has no
`EnvironmentFile=`, so the key never reaches what the agent runs. Anything it
runs also gets `STEWARD_*` stripped from its environment.

With no key, every request gets 401 and no heartbeat is sent. The key is
compared in constant time.

## New project

Inputs:

| Input | Type | Default |
|---|---|---|
| Name | string, `^[A-Za-z0-9][A-Za-z0-9._-]*$` | none |
| Folder | `~/devel`, or a folder in it that is not a repo | `~/devel` |
| Other folder | string, any path inside `~` | empty |
| Create GitHub repo | bool | on |
| Write .ccorral file | bool | on |
| Colour | none, red, green, yellow, blue, purple, cyan, orange, pink | none |
| Open Claude session | bool | on |

1. Checked at once. Other folder, when filled in, wins over Folder; it is
   expanded and resolved, must end up inside `~`, and is made if missing.
   Folder's options are rebuilt each heartbeat, so a new client folder in
   `~/devel` appears without a restart. A bad name, a name whose `FOLDER/NAME`
   exists, a folder outside `~`, a Folder not in the list, a non-bool switch
   or an unknown colour answers 400 with Steward's per-field shape
   (`error: validation`, `fields`). A second press for a name already being
   created answers 409.
2. Answered 200, then in the background:
   `create -c -t blank -n NAME -d FOLDER [--no-github] [--no-ccorral] [--colour COLOUR]`,
   FOLDER being the resolved absolute path.
   The colour goes only when the .ccorral file is on and the colour is not
   none. `create` prints the project path as its last stdout line; a non-zero
   exit fails the run with its last stderr line as the reason. Timeout 300s.
3. With Open Claude session on: `ccorral trust <dir>`, then `open -R <dir>`
   inside `systemd-run --user --scope`, the same way ccorral's own agent
   launches, so a restart of this agent never closes the terminal. A failed
   trust is logged and noted, and the launch goes ahead.
4. A heartbeat, then one notification.

## Live card

| Row | Shows |
|---|---|
| Host | the machine it runs on |
| Latest | the newest run: "NAME: created, GitHub, session open" or "NAME: failed: reason" |
| At | when that run finished |
| Recent projects | the last 10 runs; each opens to its start time, folder, the result of each step (created, GitHub repo, session launched) and any error |

A run that was in progress when the agent stopped shows as failed, "interrupted
by an agent restart". No settings.

## Notifications

All carry `source` and `icon` `create` and the hostId and service id, so a tap
opens the card.

| When | Title | Severity |
|---|---|---|
| project created, session opened or not asked for | Created NAME | info |
| project created, session launch failed | Created NAME | warning |
| `create` failed | NAME not created | warning |
| five heartbeats failed in a row (at most once an hour) | Create agent restarting | warning |

The body gives the folder and what was done, or the reason. Nothing is sent on
start, so a restart never re-announces anything.

## Heartbeats

Every 5 minutes, and after every action finishes. Every non-200 is logged.
Every outbound call has a timeout. Five failures in a row exit the agent, and
systemd restarts it.

## Make targets

| Target | Does |
|---|---|
| `steward-install` | writes the unit into `~/.config/systemd/user` with this checkout's path, reloads, and enables and starts it. No sudo |
| `steward-status` | `systemctl --user status` of the unit |
| `steward-restart` | restarts the unit |
| `steward-logs` | the last 50 journal lines |
| `steward-contract` | prints the card as JSON, sends nothing |
| `steward-icon-render` | `assets/steward-icon.svg` to a 512px PNG |
| `steward-icon` | uploads that PNG as avatar `create`, sourcing the env file inside the recipe shell so the token is never printed |

## Testing overrides

For running it against stubs: `CREATE_STEWARD_ENV`, `CREATE_STEWARD_STATE`,
`CREATE_STEWARD_PORT`, `CREATE_DEVEL_DIR`, `CREATE_BIN`, `CREATE_CCORRAL_BIN`,
`CREATE_OPEN_BIN`, and `CREATE_LAUNCH_SCOPE=0` to skip `systemd-run`.

## Status

Live since 2026-12-03 on mxj-arch-2: unit installed, fleet address registered,
key and token minted, avatar uploaded, and `steward-admin agents check create`
answers 200. The New project form needs Steward app build `2d07f7a` or later;
older builds hide every action that takes inputs. Both units are in custos's
followers list, so the card moves with the sessions like ccorral's. The agent
does not read ccorral's holder file; the custos gate alone keeps it to one
machine.

## Setting it up again

In this order on the machine holding the sessions (the key mint restarts the
unit and waits for a heartbeat, so the unit has to exist first). None of it
needs sudo:

```sh
cd ~/devel/create && make steward-install
cd ~/devel/create && roster-register
cd ~/devel/steward && scripts/mint-agent-key.sh create --target mxj-arch-2 \
    --env-file ~/.config/create/steward.env \
    --restart 'systemctl --user restart create-steward'
cd ~/devel/steward && scripts/mint-agent-token.sh create --target mxj-arch-2 \
    --env-file ~/.config/create/steward.env \
    --restart 'systemctl --user restart create-steward'
cd ~/devel/create && make steward-icon-render steward-icon
```

## Gotchas

- **`create: unrecognized option '-d'`** or the usage text as a failed run's
  reason means the installed `create` predates `-d`. Reinstall with
  `./install.sh`.
- **`error while loading shared libraries: libstd-k.so.0`** in a failed run means
  the installed `create` lacks its runpath. The agent runs under systemd, with
  none of the shell's `LD_LIBRARY_PATH`, and `/usr/local/lib` is not in the
  loader's config. `CMakeLists.txt` sets `INSTALL_RPATH`; reinstall with
  `./install.sh`. Check with `readelf -d /usr/local/bin/create | grep RUNPATH`.
