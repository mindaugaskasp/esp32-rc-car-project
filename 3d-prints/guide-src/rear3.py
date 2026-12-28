# the rear end, from the car's own model: screw holes and hinge spacings are read from its parts
MIRZ=[[-1,0,0],[0,-1,0],[0,0,1]]; MID=2*(KY-139.8)
MOUNT_Y=173.25-9.5      # the mount's two screws sit on the gearbox top's holes at y 173.25
SHOCK_TOP=(30,MOUNT_Y+15.1+4,80)
def arm_rear(m,s,zh,zb,L):
    a=asin((zb-zh)/L); dx,dz=s*cos(a),sin(a); return P(m,ARM,(s*21+L/2*dx,YR,zh+L/2*dz),r=[[0,-dz,dx],[1,0,0],[0,dx,dz]])
REAR=[P('sx_gearbox',G,(0,MID,0),r=MIRZ),P('rx_gearbox_top',G,(0,MID,0),r=MIRZ)]
RL,RU=79.,77.5; PIN_X=21+(RL*cos(asin((KZ-24.75+5)/RL))+RU*cos(asin((KZ+24.75-45)/RU)))/2
for s in(1,-1):
    REAR+=[arm_rear('rx_arm_up',s,45,KZ+24.75,RU),arm_rear('rx_arm_low' if s>0 else 'rx_arm_low_left',s,-5,KZ-24.75,RL)]
    REAR.append(P('rx_hub',ARM,(s*(PIN_X+4.5),YR,KZ),r=[[1,0,0],[0,0,-1],[0,1,0]] if s>0 else [[-1,0,0],[0,0,1],[0,1,0]]))
REAR+=[P('rx_shock_mount',ARM,(0,MOUNT_Y,70),r=[[1,0,0],[0,0,-1],[0,1,0]]),P('rx_shock_mount',ARM,(0,MID-MOUNT_Y,70),r=[[-1,0,0],[0,0,1],[0,1,0]])]
REAR+=[P('rx_pin','#ced4da',(s*21,y,-5),r=r) for s in(1,-1) for y,r in((178,None),(-152,MIRZ))]      # the frame ends' outer faces
exec(open('susp3.py').read())
