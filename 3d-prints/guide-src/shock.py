# Sizes of the coil-over shock, a stand-in drawn to fit between the car's screw holes. Not measured from the real shock.
# bought_meshes.py draws it from these, in three pieces so it can telescope; suspension.py moves the pieces.
EYE_TO_EYE_FREE_MM = 110.2          # with the spring relaxed: just more than the shocks need over the travel shown
LOWER_EYE_TO_SEAT_MM = 14.5         # lower eye to the spring's lower seat
UPPER_EYE_TO_SEAT_MM = 39.          # upper eye down to the spring's upper seat
SPRING_FREE_MM = EYE_TO_EYE_FREE_MM - LOWER_EYE_TO_SEAT_MM - UPPER_EYE_TO_SEAT_MM
