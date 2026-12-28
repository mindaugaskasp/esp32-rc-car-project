# the car's center shaft, along y at the height of the gears: a plain rod, joined by a sleeve at each end to a differential's input shaft.
# The rear input shaft also carries the big gear, so the rear sleeve sits just ahead of that gear.
SHAFT_R=2.5; SHAFT_Z=25
COUPLER_R,COUPLER_LEN=6,20        # a stand-in sleeve: the shop's page gives no outer size
FRONT_BOX_FACE,REAR_BOX_FACE=118,-92      # where the input shafts leave the car's own gearboxes
SPUR_FRONT=-80.6                  # the big gear's front face
REAR_COUPLER=SPUR_FRONT+1; FRONT_COUPLER=FRONT_BOX_FACE-2-COUPLER_LEN      # each sleeve's rear end
ROD_FROM=REAR_COUPLER+COUPLER_LEN/2; ROD_LEN=FRONT_COUPLER+COUPLER_LEN/2-ROD_FROM      # the rod ends in the middle of each sleeve
INPUT_REAR=REAR_BOX_FACE-2; INPUT_LEN=ROD_FROM-INPUT_REAR      # an input shaft, from just inside its gearbox to the middle of its sleeve
INPUT_FRONT=ROD_FROM+ROD_LEN+INPUT_LEN      # the front one runs backward from here
