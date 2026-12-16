# Observations

## Activity 1

On the oscilloscope we observed the CAN frames being sent on the TX line and being received on the RX line. The terminal on the RX Pico was also correctly printing the message and its ID at the correct interval.

## Activity 2

We observed the low priority Pico receiving the high priority message continuously, and the high priority Pico never received any low priority messages. On the oscilloscope, the RX lines on both transceivers and the TX line on the high priority Pico showed continuous back to back CAN frames, about one every 200 microseconds. The TX line on the low priority Pico did not show full frames. It only showed short pulses in every frame slot, which we're guesssing is from the queued message losing arbitration on the first few bits every time.

## Activity 2 (part 2)

We added a busy wait after each send on the high priority (babbling) Pico and slowly increased it. For this part we slowed down the CAN bus to 125 kbit/s to allow for long micro second wait times to not immediately give room for the low priority queue to win a frame

At 0 through 500 microseconds the low priority Pico was still starved and no low priority messages got through. This is because the high priority Pico was queuing frames faster than the bus could send them, so there was always a high priority frame waiting and it won arbitration every time.

At 1000 microseconds the low priority messages were consistently received every second. Suggesting that the high priority Pico left the bus idle long enough for the low priority frame to win the bus consistently.