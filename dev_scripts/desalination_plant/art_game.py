"""Desalination Plant, the tiles as they are in the game: the second pass, with the pieces of the third that the owner picked on 17 December 2026 (pipes, valve
basin, grille and rubble). "If I'd dint comment on it don't change it", so the chimneys, hand wheels, channels, broken walls and the rest are the second pass's."""
import art_depth
import art_gen3
from art_depth import *  # noqa: F401,F403

pipe, pipe_v, glass, grille, rubble = art_gen3.pipe, art_gen3.pipe_v, art_gen3.glass, art_gen3.grille, art_gen3.rubble


def basin(pos, a_state, b_state, sides="NESW"):
    """the new basin, its mouths cut for the old channels"""
    return art_gen3.basin(pos, a_state, b_state, sides, art_depth.channel_h, art_depth.channel_v)
