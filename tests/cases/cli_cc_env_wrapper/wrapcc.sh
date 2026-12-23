#!/bin/sh
echo "WRAP_CC_INVOKED" >&2
exec cc "$@"
