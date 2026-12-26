"""
The weather / time-of-day colours (approved 2026-11-17): each key's label and (dark, face, light) ramp.
mock_start_bw2.py / export_start_bw2.py build the U1d place and clock pills from STYLES; round 3's capped
location pill that this file first drew is gone (U1d).
"""

# key: (label, (dark, face, light), weathers it covers)
STYLES = {
    "clear": ("Clear", ((48, 120, 48), (88, 176, 72), (160, 216, 120)), "NONE, SUNNY, SUNNY_CLOUDS (normal outdoor weather)"),
    "sun": ("Harsh sun", ((152, 40, 40), (224, 72, 48), (248, 152, 96)), "DROUGHT"),
    "rain": ("Rain", ((32, 64, 144), (56, 112, 216), (120, 176, 248)), "RAIN, DOWNPOUR"),
    "storm": ("Thunderstorm", ((40, 40, 104), (72, 72, 168), (136, 136, 224)), "RAIN_THUNDERSTORM"),
    "snow": ("Snow", ((56, 128, 184), (104, 184, 232), (184, 224, 248)), "SNOW"),
    "fog": ("Mist / fog", ((88, 88, 104), (144, 144, 160), (200, 200, 208)), "FOG_HORIZONTAL, FOG_DIAGONAL, FOG"),
    "smog": ("Toxic smog", ((88, 32, 112), (136, 56, 160), (192, 120, 216)), "THICK_SMOG"),
    "sand": ("Sandstorm", ((112, 72, 32), (176, 128, 72), (224, 184, 120)), "SANDSTORM"),
    "ash": ("Volcanic ash", ((56, 48, 48), (104, 96, 96), (160, 152, 144)), "VOLCANIC_ASH"),
    "cloud": ("Overcast", ((72, 88, 104), (112, 136, 152), (168, 192, 200)), "SHADE"),
    "water": ("Underwater", ((24, 96, 112), (40, 152, 160), (104, 208, 208)), "UNDERWATER, UNDERWATER_BUBBLES"),
    "indoor": ("Indoors (unchanged)", None, None, "indoor / underground maps keep the purple pin"),
    # start menu clock pill (bottom left): the cap follows the time of day, not the weather
    "clock_morning": ("Morning", ((160, 64, 104), (224, 112, 144), (248, 184, 192)), "TIME_MORNING: sunrise"),
    "clock_day": ("Day", ((168, 104, 16), (232, 160, 32), (248, 216, 104)), "TIME_DAY: sun"),
    "clock_evening": ("Evening", ((144, 48, 32), (208, 96, 40), (248, 160, 88)), "TIME_EVENING: sunset"),
    "clock_night": ("Night", ((24, 32, 88), (48, 64, 144), (112, 136, 208)), "TIME_NIGHT: moon"),
}
ORDER = list(STYLES)
