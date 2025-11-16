Olivia Smith, smit8997
Assignment 1d

To compile on mac:
- run 'make' command in the root directory
- you may need to chmod executable permissions

After its compiled, to use the program, run the following command: 

./raytrace <input filename> <output filename>

Do not include extensions in the file names
Ensure that the input file does not have any blank
lines preceding or after each command

Ensure that the input file in inside the input directory
your output ppm will appear in the output folder

There is a sample existing in both directories for your
convenience

The program now handle reflections and refractions in our program.
You can easily change the max depth of rays by navigating to the
illuminate function in Helper.cpp & changing the deepest value at the top

I believe all the major functionalities are correct, save for the total
internal reflection and another bug (which I believe may be an underlying cause
for the TIR error) that causes acne on translucent objects. I will try to hash it out, 
but I really need to get something turned in!

If you want to move your eyeballs over the problem area, I commented out my
attempt at TIR which begins at line 325 in helper.cpp. Since I commented this out,
unused variable warnings will probably pop up during compile time

Lastly, the program has exended the shadecast function as requested
to accomodate semi-translucent spheres appropriately

Final disclaimer: odd behavior may come from intersecting objects

]