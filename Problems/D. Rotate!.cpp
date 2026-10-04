/*
 * Run a dfs, and store the time for each cycle element.
 * Now for that cycle only, store the time required to get to the q from p (number of turns)
 * in a global map (same for all the cycles) count[numberOfRequiredTurnsForI + (lengthOfCycle)*y] for any y.;
 *
 * And the answer is simply the max count value
 *
 * We can't keep marking it for every y.
 * also the length of each cycle is different, and in the map, we'll need to do our final max check after getting all the values. The answer obviously isn't about manually going through every single element...or is it?...ok nvm it isn't....like, it'll take 2e5/lengthOfThatCycle for each element in the cycle, so 2e5 iterations for the number of cycles, which could be n too, so, 2e5 * 2e5...which will give TLE
 */

/*
 * or...
 * yi = (x-ai)/bi....x can be 1 to K, and at once, how many yi's can be ints at once?
 */
