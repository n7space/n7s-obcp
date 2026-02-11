import obcptime

s, ms = obcptime.gettime()
obcptime.wait(500)
obcptime.waituntil(s + 2, ms + 100)
