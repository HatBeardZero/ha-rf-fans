import os
import sys, asyncio, aioesphomeapi
ADDR="0111110100100101"
code=sys.argv[1]; reps=int(sys.argv[2]) if len(sys.argv)>2 else 12
bits = code if len(code)==26 else ADDR+code
async def main():
    c = aioesphomeapi.APIClient(os.environ.get('FAN_RF_HOST', 'fan-rf.local'), 6053, None)
    await c.connect(login=True)
    _,svcs = await c.list_entities_services()
    s = next(x for x in svcs if x.name=='send_code')
    await c.execute_service(s, {'bits': bits, 'repeats': reps})
    print('sent', bits, 'x', reps)
    await asyncio.sleep(1)
    await c.disconnect()
asyncio.run(main())
