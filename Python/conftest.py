"""Pytest bootstrap: ensure the Python/ project root is importable.

``tools`` is a PEP 420 namespace package and ``unreal_mcp_server``/``log_setup``
are top-level modules; both resolve when this directory is on ``sys.path``.
"""

import os
import sys

_ROOT = os.path.dirname(os.path.abspath(__file__))
if _ROOT not in sys.path:
    sys.path.insert(0, _ROOT)
