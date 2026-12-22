"""Simulate Snap transactions without modifying system software."""

import json
import os
from pathlib import Path
import sys
import time


root = Path(os.environ["APP_CENTER_TRANSACTION_FIXTURE_DIR"])
root.mkdir(parents=True, exist_ok=True)

request = json.loads(sys.stdin.readline())
operation = request["op"]


def emit(event, **fields):
    print(json.dumps(dict(event=event, **fields)), flush=True)


def application(identifier, name):
    installed = (root / f"{identifier}.installed").exists()

    return dict(
        id=identifier,
        name=name,
        source="snap",
        scope="system",
        summary="Transaction test application",
        icon="application-x-executable",
        installed=installed,
        desktop_app=True,
        is_application=True,
        install_key=f"snap-{identifier}",
        version="1.0",
        channel="stable",
        details_loaded=True,
        can_open=False,
        screenshots=[],
    )


items = [
    application("example-browser", "Example Browser"),
    application("example-editor", "Example Editor"),
]

def permission_inventory():
    connected = not (root / "camera.disabled").exists()

    slot = dict(snap="snapd", slot="camera")

    return dict(
        manageable=True,
        permissions=[
            dict(
                plug="camera",
                interface="camera",
                label="Camera",
                connected=connected,
                connections=[slot] if connected else [],
                candidate_slots=[slot],
            )
        ],
    )


if operation == "discover":
    result = dict(items=[], warnings=[])

elif operation == "list":
    result = dict(items=items, warnings=[], total=len(items))

elif operation == "library":
    result = dict(
        items=[item for item in items if item["installed"]],
        warnings=[],
        complete=True,
    )

elif operation == "details":
    result = dict(item=request["target"], warnings=[])

elif operation == "update_inventory":
    result = dict(items=[], warnings=[], complete=True)

elif operation == "update_check_status":
    result = {}

elif operation == "snap_permissions":
    assert request["target"]["source"] == "snap"
    assert request["target"]["id"] == "example-browser"

    result = permission_inventory()

elif operation == "set_snap_permission":
    assert request["target"]["source"] == "snap"
    assert request["target"]["id"] == "example-browser"
    assert request["plug"] == "camera"

    connected = permission_inventory()["permissions"][0]["connected"]

    assert request["expected_connected"] == connected
    assert type(request["enabled"]) is bool

    (root / "permission-request.json").write_text(
        json.dumps(request)
    )

    emit("progress", message="Changing permission", percent=None)

    if (root / "permission-denied").exists():
        emit("result", ok=False, error="Authorization denied.")
        sys.exit(1)

    if request["enabled"]:
        (root / "camera.disabled").unlink(missing_ok=True)
    else:
        (root / "camera.disabled").touch()

    result = permission_inventory()

elif operation == "plan":
    assert request["target"]["source"] == "snap"
    assert request["action"] == "install"

    result = dict(plan=dict(
        target=request["target"],
        action="install",
        fingerprint="a" * 64,
        changes=[],
        note="Simulated Snap installation",
    ))

elif operation == "apply":
    plan = request["plan"]

    assert plan["fingerprint"] == "a" * 64
    assert plan["action"] == "install"

    identifier = plan["target"]["id"]
    assert identifier in ("example-browser", "example-editor")

    (root / "apply.json").write_text(json.dumps(plan))

    emit("progress", message="Downloading Snap", percent=25)

    deadline = time.monotonic() + 30

    while not (root / "complete").exists():
        if time.monotonic() >= deadline:
            emit("result", ok=False, error="Fixture timed out.")
            sys.exit(1)

        time.sleep(0.05)

    if (root / "fail").exists():
        emit("result", ok=False, error="Simulated Snap failure.")
        sys.exit(1)

    emit("progress", message="Configuring Snap", percent=None)

    (root / f"{identifier}.installed").touch()

    result = dict(message="Installation complete.")

else:
    raise RuntimeError(f"Unsupported fixture operation: {operation}")

emit("result", ok=True, **result)
