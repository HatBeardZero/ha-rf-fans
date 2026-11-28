import os
import sys; sys.stdout.reconfigure(encoding="utf-8", errors="replace")
import asyncio, sys, time, aioesphomeapi
secs = int(sys.argv[1]) if len(sys.argv) > 1 else 30
async def main():
    c = aioesphomeapi.APIClient(os.environ.get('FAN_RF_HOST', 'fan-rf.local'), 6053, None)
    await c.connect(login=True)
    def cb(m):
        t=m.message.decode(errors='replace') if isinstance(m.message, bytes) else m.message; print(f'T{time.time():.2f} {t}', flush=True)
    c.subscribe_logs(cb, log_level=aioesphomeapi.LogLevel.LOG_LEVEL_VERY_VERBOSE)
    await asyncio.sleep(secs)
    await c.disconnect()
asyncio.run(main())
