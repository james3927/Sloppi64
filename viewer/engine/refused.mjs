/** Thrown when a match can't be played; the message is shown to the person as it is. */
export class Refused extends Error {}
/** A whole replay file of a match that ended before its first step: nothing to watch, and nothing wrong with the file. */
export class Empty extends Refused {}
