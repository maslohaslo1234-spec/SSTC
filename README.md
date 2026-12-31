# SSTC
My first tesla coil designed from scratch. It's a solid state tesla coli, running on 48V. I designed a custom PCB with full bridge and microcontroller interrupter, 3d models to print on a 3d printer and custom code for this project. I am building it because I thing tesla coils are really cool and I will probably learn and already lernt a lot from this project.

### Full 3D Assembly (CAD + PCB)
![Full 3D Assembly](images/assembly.png)

### PCB Design
![PCB 3D](images/pcb_3d.png)

![PCB 3D](images/pcb_2d.png)

### Schematic
![Schematic](images/schematic.png)

### Wiring Diagram
![Wiring Diagram](PCB/wiring_diagram.png)

## Key Specs & Design Notes
- Secondary coil: ~205mm pvc pipe, 0.22mm wire
- Primary coil: 3d printed coil former max 7 loops expected 3-4 loops, 1.5-2.5mm wire
- C_P3, C13–C16, R1–R4 for now do not place components they will be used for otional snubbers and they also make future upadate to DRSSTC posiible on the same PCB.
- The borad is 100mmx100mm and was routed by hand

OnShape link :https://cad.onshape.com/documents/3bd4a68f9c01cefcf3bf6e76/w/c9c36473a01a78889dd8403e/e/2bfe88f258e5b12638b85558

## Repository structure
/bom.csv — complete BOM with links and shipping information
/hardware/ — KiCad files, gerbers.zip, schematic PDF, wiring_diagram
/cad/ — full assembly file (Assembly.step) + individual component .step files + STL files to print
/firmware/SSTC/SSTC.ino/ Code made using AI not tested but compiles and I checked it with my (small) knowledge abou coding
/images/ — scrennshots of the desing
