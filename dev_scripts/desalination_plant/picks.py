"""Desalination Plant rebuilt: the sheets for the owner's picks of 17 December 2026. The crane's top and the cut-open tube before and after, and look A2 with all the
picked pieces in it. The checks are joined.py's:  python -B dev_scripts/desalination_plant/joined.py --check"""
import exterior as ex
import art_gen3
import compare as co
import joined
import kit
import rebuild as R

if __name__ == "__main__":
    sand, floor = lambda im: co.on(im, co.SAND), lambda im: co.on(im, co.FLOOR)
    place = (11 * 16, 11 * 16, 25 * 16, 25 * 16)
    kit.sheet("43_crane.png", "The crane, before and after its perspective pass", [
        ("V1: the top is flat and side-on", sand(art_gen3.crane_flat())), ("V2: the top is solid", sand(art_gen3.crane())),
        ("V1, in place", joined.site_blue(flat=True).render().crop(place)), ("V2, in place", joined.site_blue().render().crop(place))], 3, 2, (
        "You see the top of the arm as well as its front, the roof of the cab, and the top of the weight. The peak has four legs.",
        "It turns on a ring, and the cab hangs in front of the mast. The cab is pale now, with a window. The mast and the foot haven't changed."))
    hall = (11 * 16, 3 * 16, 29 * 16, 17 * 16)
    kit.sheet("44_cut_open_tube.png", "The cut-open tube for visitors, before and after", [
        ("V1", floor(art_gen3.cutaway_flat())), ("V2", floor(art_gen3.cutaway_turned()))], 8, 2, (
        "White casing, the membrane rolled up inside it, and the pipe down the middle that carries the clean water out.",
        "Same outline, shading and blue band as the tubes in the racks. It's a little fatter than they are, so you can see the roll."))
    kit.sheet("45_cut_open_tube_hall.png", "The cut-open tube in the membrane hall", [
        ("V1", R.membrane_hall(tube=1).render().crop(hall)), ("V2", R.membrane_hall(tube=2).render().crop(hall))], 3, 2)
    whole = (2 * 16, 11 * 16, 44 * 16, 36 * 16)
    kit.sheet("46_a2_picked.png", "Look A2 with your picks", [
        ("Building work", joined.site_blue().render().crop(whole)), ("Finished", joined.look_blue().render().crop(whole))], 2, 2, (
        "New tank, transformer, crane, pipes and membrane tubes. Scaffolding and steel frame as they were before.",
        "New tiles: building work %d, finished %d." % tuple(ex.count(f())["new"] for f in (joined.site_blue, joined.look_blue))))
    kit.sheet("47_hall_picked.png", "The membrane hall with your picks", [("The blue pumps are back", R.membrane_hall(tube=2).render())], 3, 1)
    kit.sheet("48_cut_open_tube_shaded.png", "The cut-open tube: side on again, with better shading", [
        ("V1", floor(art_gen3.cutaway_flat())), ("V3", floor(art_gen3.cutaway())),
        ("V1, in the hall", R.membrane_hall(tube=1).render().crop((15 * 16, 8 * 16, 27 * 16, 17 * 16))), ("V3, in the hall", R.membrane_hall().render().crop((15 * 16, 8 * 16, 27 * 16, 17 * 16)))], 5, 2, (
        "V1's drawing, with the same outline, layers and stand. Only the shading has changed.",
        "Each layer is round now, and in shade where it comes out of the one before. The tube throws a shadow on its stand."))
