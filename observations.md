# Observations

## Activity 1

On the oscilloscope we observed the CAN frames being sent on the TX line and being received on the RX line. The terminal on the RX Pico was also correctly printing the message and its ID at the correct interval.

## Activity 2

We observed the low priority Pico receiving the high priority message continuously, and the high priority Pico never received any low priority messages. On the oscilloscope, the RX lines on both transceivers and the TX line on the high priority Pico showed continuous back to back CAN frames, about one every 200 microseconds. The TX line on the low priority Pico did not show full frames. It only showed short pulses in every frame slot, from the ACK bit it sends for each high priority frame and from it trying to start its own frame and losing arbitration on the first ID bit. Even though the low priority Pico only queues a message once per second, that message stays queued and is retried at every gap between frames, so it never gets onto the bus.

## Activity 2 (part 2)

We added a short busy wait loop of 100 iterations between the high priority sends so the bus would have small gaps. With this, the low priority messages got through most of the time at about once per second. Sometimes there was a longer delay followed by two low priority messages arriving close together. This happens when the low priority frame misses a gap and loses arbitration again, so the next second's message gets queued behind it and both are sent once a gap opens up. On the oscilloscope, the TX line on the low priority Pico now showed full CAN frames about every second, and the TX line on the high priority Pico still showed full CAN frames continuously.

We also tried a wait loop of 50 iterations. The behavior was pretty much the same, with the low priority messages still getting through at about once per second, but some of the delays were a little longer. The oscilloscope showed the same behavior as with 100 iterations.

At 10 iterations the same behavior was observed.
