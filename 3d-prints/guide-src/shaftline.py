# The car's center shaft, along y at the height of the gears: a rod, joined by a sleeve at each end to an input shaft.
# The rear input shaft also carries the big gear, so the rear sleeve sits just ahead of it. Mm; y in the car's axes.
SHAFT_RADIUS_MM = 2.5
SHAFT_HEIGHT_MM = 25

# a stand-in sleeve: the shop's page gives no outer size
COUPLER_RADIUS_MM = 6
COUPLER_LENGTH_MM = 20

# where the input shafts leave the car's own gearboxes
FRONT_GEARBOX_FACE_Y = 118
REAR_GEARBOX_FACE_Y = -92
SPUR_FRONT_FACE_Y = -80.6       # the big gear's front face

SPUR_TO_COUPLER_GAP_MM = 1
COUPLER_TO_GEARBOX_GAP_MM = 2
INPUT_SHAFT_INSIDE_GEARBOX_MM = 2

# each sleeve's rear end
REAR_COUPLER_Y = SPUR_FRONT_FACE_Y + SPUR_TO_COUPLER_GAP_MM
FRONT_COUPLER_Y = FRONT_GEARBOX_FACE_Y - COUPLER_TO_GEARBOX_GAP_MM - COUPLER_LENGTH_MM

# the rod ends in the middle of each sleeve
ROD_REAR_END_Y = REAR_COUPLER_Y + COUPLER_LENGTH_MM / 2
ROD_LENGTH_MM = FRONT_COUPLER_Y + COUPLER_LENGTH_MM / 2 - ROD_REAR_END_Y

# an input shaft, from just inside its gearbox to the middle of its sleeve. The front one runs backward from its y
REAR_INPUT_SHAFT_Y = REAR_GEARBOX_FACE_Y - INPUT_SHAFT_INSIDE_GEARBOX_MM
INPUT_SHAFT_LENGTH_MM = ROD_REAR_END_Y - REAR_INPUT_SHAFT_Y
FRONT_INPUT_SHAFT_Y = ROD_REAR_END_Y + ROD_LENGTH_MM + INPUT_SHAFT_LENGTH_MM
