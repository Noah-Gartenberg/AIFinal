# AIFinal

Project Name: Index-agnostic-Chromosome-Genetic-Algorithm-With-Player-Driven-Selection-And-Returning-Attributes ---- IACGAWPDSARA, for short :)

Project Description: My project entailed creating a genetic algorithm for which 
Values were agnostic of the index they were in of the chromosome to define what it affected
Each instance of a chromosome could have different attributes
The system could be used in a video game (hence all of the above — to make development easier) 
Where the player would effectively fill the role of the fitness function to some extent.

<ol>
  <li>Download Unreal engine 5.7.4</li>
  <li>Make a fork of the repository</li>
  <li>Once it’s all downloaded, double click the .uproject file</li>
  <li>The code will need to compile — to generate the binaries — I recommend using the rider IDE by jetbrains, but visual studio should work but turn off intellisense it won’t compile with that on</li>
  <li>When it opens for the first time, unreal engine is going to take a hot second — I advise getting up, stretching, getting a cup of tea, etc… It will be a while.</li>
  <li>Once compiled and it’s all open, see below</li>
</ol>

Running it:
<ol>
  <li>If it isn’t open already, click the button on the bottom left that says content drawer & navigate to Content>Levels and double click Playground</li>
  <li>Once the level opens, go back to Content and then navigate to Content>Subsystems and open all three files there by double clicking — the system will not work properly without having these open <ol>
    <li>You can also tweak the values here if you so wish, though I’d advise not going below zero with some of them</li>
  </ol></li>
  <li>You can also navigate back a level, back to Blueprints, and open test blueprints, and change the variables in the data table or the curve. </li>
  <li>Once you’re ready, press the green sideways triangle button at the top and you’ll enter play mode.
  <ol><li>Ideally, everything will work out of debug mode — and it should — but I got burned earlier tonight because Unreal Engine has a subsystem class called GameInstanceSubsystem that inherits an Initialize method… the GameInstance calls that event before the subsystems are created so that method in the GameInstanceSubsystem class never fires and that ate a full hour of my time because nowhere does it mention that in the suddenly lacking documentation…</li></ol></li>
  <li>Control the camera with your mouse, and move with the wasd keys</li>
  <li>There are three boxes with text that explains what they will do if you enter them. The white cubes are the stand ins for the enemies</li>
</ol>

Overview of sample use cases & results: Currently there are three major sample cases this system can cover, because I did not have time to implement actual functionality —
<ol>
  <li>Player dies, triggering an evolution that is meant to make enemies a little easier</li>
  <li>Player kills enough enemies without dying that they evolve reactively to match the player’s skills</li>
  <li>Player dies after killing many enemies, leading to the enemies getting an extra boost to their capabilities</li>
</ol>

Proof it works:
<ul>
  <li>Unfortunately, I do not have the time to make a widget to prove it works fully, so there are two options:</li>
  <ol>
    <li>Trust me, and while playing, trigger any of the above cases, and then eject (click the thin upwards pointing grey triangle over the grey rectangle of the same shade to the right of the play button from earlier, and select one of the enemies. In the details panel, you will see that the enemy’s Chromosome has a dropdown triangle — click that and you can see how many items it has and that it changes (I know this option really doesn’t work too well for this project).</li>
  <li>Close unreal engine and open Rider or maybe visual studio.Add breakpoints at spots where you want to see if the values change and then press the play in debug mode button. The names won’t show, but when you hover over the values in the ide they should preview. you’ll see they’re there and that’s kind of proof.</li>
  </ol>
</ul>
Code Points of entry:
<ol>
  <li>The genetic algorithm functionality exists in the genetic algorithm module, but the AIEnemy module has classes that hook into it</li>
  <li>The subsystems folders are where most code execution happens</li>
</ol>

