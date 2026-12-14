import fs from "node:fs/promises";
import { Presentation, PresentationFile } from "@oai/artifact-tool";

const draftDir = ".presentation-draft";
const outputDir = "presentation_output";
await fs.mkdir(draftDir, { recursive: true });
await fs.mkdir(outputDir, { recursive: true });

const C = {
  navy: "#0F172A",
  slate: "#334155",
  muted: "#64748B",
  light: "#F8FAFC",
  line: "#CBD5E1",
  teal: "#0F766E",
  cyan: "#06B6D4",
  green: "#16A34A",
  white: "#FFFFFF",
};
const lineNone = { style: "solid", fill: "none", width: 0 };
const presentation = Presentation.create({ slideSize: { width: 1280, height: 720 } });

function box(slide, {name, left, top, width, height, fill="none", line=lineNone, text="", size="18pt", color=C.navy, bold=false, align="left"}) {
  const shape = slide.shapes.add({ name, geometry: "textbox", position: { left, top, width, height }, fill, line });
  shape.text = text;
  shape.text.style = { fontSize: size, color, bold, align, verticalAlign: "middle" };
  return shape;
}
function rect(slide, {name, left, top, width, height, fill, radius=false}) {
  return slide.shapes.add({ name, geometry: radius ? "roundRect" : "rect", position: { left, top, width, height }, fill, line: lineNone });
}
function title(slide, kicker, headline, subtitle="") {
  box(slide, {name:"kicker", left:72, top:42, width:1100, height:24, text:kicker.toUpperCase(), size:"11pt", color:C.teal, bold:true});
  box(slide, {name:"title", left:72, top:74, width:1136, height:56, text:headline, size:"28pt", color:C.navy, bold:true});
  if (subtitle) box(slide, {name:"subtitle", left:72, top:136, width:1136, height:34, text:subtitle, size:"15pt", color:C.muted});
}
function footer(slide, n) {
  box(slide, {name:"footer", left:72, top:680, width:1136, height:18, text:`CS240 Final Project                                             ${n} / 5`, size:"9pt", color:C.muted});
}

// Slide 1
{
  const s = presentation.slides.add(); s.background.fill = C.navy;
  rect(s,{name:"accent",left:0,top:0,width:18,height:720,fill:C.cyan});
  box(s,{name:"kicker",left:86,top:105,width:600,height:28,text:"CS240 FINAL PROJECT",size:"14pt",color:C.cyan,bold:true});
  box(s,{name:"headline",left:86,top:155,width:760,height:150,text:"Accumulator language\nC++ assembler and interpreter",size:"34pt",color:C.white,bold:true});
  box(s,{name:"sub",left:90,top:340,width:620,height:70,text:"From a Part I specification to a runnable machine with tests, demos, and documented results.",size:"18pt",color:"#CBD5E1"});
  rect(s,{name:"metricPanel",left:850,top:160,width:300,height:300,fill:C.slate,radius:true});
  box(s,{name:"metric1",left:885,top:205,width:220,height:55,text:"28",size:"38pt",color:C.cyan,bold:true,align:"center"});
  box(s,{name:"metric1l",left:885,top:260,width:220,height:32,text:"passing tests",size:"16pt",color:C.white,align:"center"});
  box(s,{name:"metric2",left:885,top:315,width:220,height:55,text:"2",size:"38pt",color:C.cyan,bold:true,align:"center"});
  box(s,{name:"metric2l",left:885,top:370,width:220,height:32,text:"required demos",size:"16pt",color:C.white,align:"center"});
  box(s,{name:"authors",left:86,top:585,width:700,height:30,text:"Riley Desgroseilliers and Quentin Goff",size:"15pt",color:C.white});
  box(s,{name:"course",left:86,top:620,width:700,height:24,text:"Dabish, Section 02",size:"12pt",color:"#CBD5E1"});
}

// Slide 2
{
  const s = presentation.slides.add(); s.background.fill = C.light;
  title(s,"01 / Goal","Make the Part I language executable","A small, inspectable toolchain turns assembly source into machine behavior");
  const y=265, w=250, h=120;
  [
    [80,"Assembly source","Labels, directives, comments, and mnemonics",C.navy],
    [380,"Two-pass assembler","Resolve symbols, validate operands, encode words",C.teal],
    [680,"16-bit machine","Memory, accumulator, flags, stack, and I/O",C.slate],
    [980,"Observable result","55, HELLO, or another program output",C.cyan],
  ].forEach(([x,head,body,color],i)=>{
    rect(s,{name:`step${i}`,left:x,top:y,width:w,height:h,fill:color,radius:true});
    box(s,{name:`step${i}head`,left:x+18,top:y+20,width:w-36,height:30,text:head,size:"18pt",color:C.white,bold:true,align:"center"});
    box(s,{name:`step${i}body`,left:x+18,top:y+55,width:w-36,height:48,text:body,size:"12pt",color:C.white,align:"center"});
    if(i<3) box(s,{name:`arrow${i}`,left:x+w+10,top:y+42,width:40,height:30,text:"→",size:"26pt",color:C.muted,bold:true,align:"center"});
  });
  box(s,{name:"note",left:150,top:470,width:980,height:72,text:"The same executable assembles and runs the examples. That makes the demonstrations a test of the language implementation, not a manually prepared answer.",size:"19pt",color:C.navy,bold:true,align:"center"});
  footer(s,2);
}

// Slide 3
{
  const s = presentation.slides.add(); s.background.fill = C.light;
  title(s,"02 / Implementation","The machine model stays small but complete","The implementation follows the approved instruction set and exposes every important state change");
  rect(s,{name:"leftPanel",left:72,top:215,width:520,height:385,fill:C.white,radius:true});
  box(s,{name:"leftHead",left:100,top:242,width:420,height:30,text:"Assembler",size:"20pt",color:C.teal,bold:true});
  ["First pass records labels and addresses","Second pass encodes instructions","Supports .ORG and .WORD","Reports invalid symbols and operands"].forEach((t,i)=>box(s,{name:`a${i}`,left:108,top:300+i*54,width:430,height:38,text:"•  "+t,size:"16pt",color:C.slate}));
  rect(s,{name:"rightPanel",left:630,top:215,width:578,height:385,fill:C.navy,radius:true});
  box(s,{name:"rightHead",left:660,top:242,width:500,height:30,text:"Interpreter state",size:"20pt",color:C.cyan,bold:true});
  ["16-bit accumulator and 12-bit PC","4096 words of shared memory","Zero and carry flags","16-entry CALL / RET stack","Ports 0, 1, and 2 for I/O"].forEach((t,i)=>box(s,{name:`m${i}`,left:668,top:300+i*48,width:500,height:34,text:"•  "+t,size:"16pt",color:C.white}));
  footer(s,3);
}

// Slide 4
{
  const s = presentation.slides.add(); s.background.fill = C.light;
  title(s,"03 / Demo results","Both required programs matched their expected output","The demos exercise loops, labels, flags, memory, subroutines, and I/O");
  const x=[90,430,820], widths=[300,360,300];
  ["Program","Input / command","Expected = actual"].forEach((t,i)=>{rect(s,{name:`th${i}`,left:x[i],top:220,width:widths[i],height:52,fill:C.navy});box(s,{name:`tht${i}`,left:x[i]+12,top:231,width:widths[i]-24,height:28,text:t,size:"16pt",color:C.white,bold:true,align:i===2?"center":"left"});});
  const rows=[
    ["Sum 1 through 10","sum.asm","55"],
    ["Lowercase to uppercase","uppercase.asm --input hello","HELLO"],
    ["Multiplication","multiply.asm","42"],
  ];
  rows.forEach((r,ri)=>{const y=272+ri*82; [0,1,2].forEach((i)=>rect(s,{name:`r${ri}${i}`,left:x[i],top:y,width:widths[i],height:70,fill:i===2?"#DCFCE7":C.white})); box(s,{name:`r${ri}0t`,left:x[0]+16,top:y+20,width:widths[0]-32,height:30,text:r[0],size:"16pt",color:C.navy,bold:true}); box(s,{name:`r${ri}1t`,left:x[1]+16,top:y+20,width:widths[1]-32,height:30,text:r[1],size:"15pt",color:C.slate}); box(s,{name:`r${ri}2t`,left:x[2]+16,top:y+16,width:widths[2]-32,height:38,text:r[2],size:"25pt",color:C.green,bold:true,align:"center"});});
  box(s,{name:"takeaway",left:130,top:560,width:1020,height:48,text:"The implementation produces the specified results from source programs at runtime.",size:"19pt",color:C.teal,bold:true,align:"center"});
  footer(s,4);
}

// Slide 5
{
  const s = presentation.slides.add(); s.background.fill = C.light;
  title(s,"04 / Testing and lessons","28 tests passed; the next step is better visibility","The project is reliable for the approved scope, with a clear path for future improvement");
  rect(s,{name:"testCard",left:72,top:220,width:380,height:300,fill:C.teal,radius:true});
  box(s,{name:"testNum",left:112,top:260,width:300,height:70,text:"28",size:"48pt",color:C.white,bold:true,align:"center"});
  box(s,{name:"testLabel",left:112,top:335,width:300,height:38,text:"tests passed",size:"22pt",color:C.white,bold:true,align:"center"});
  box(s,{name:"testDetail",left:105,top:405,width:315,height:70,text:"Normal programs plus flags, invalid input, stack faults, illegal instructions, and infinite-loop protection.",size:"14pt",color:C.white,align:"center"});
  rect(s,{name:"lessonPanel",left:500,top:220,width:708,height:300,fill:C.white,radius:true});
  box(s,{name:"lessonsHead",left:535,top:250,width:630,height:30,text:"Lessons learned",size:"20pt",color:C.navy,bold:true});
  box(s,{name:"lessons",left:535,top:300,width:625,height:145,text:"• Encoding and interpreter behavior must agree exactly.\n• Edge-case tests make faults explainable.\n• A debugger would make the machine easier to teach and inspect.",size:"17pt",color:C.slate});
  box(s,{name:"close",left:110,top:580,width:1060,height:38,text:"Limitation: the tool supports the approved instruction set, not a full general-purpose assembler.",size:"15pt",color:C.muted,align:"center"});
  footer(s,5);
}

async function writeBlob(path, blob) { await fs.writeFile(path, new Uint8Array(await blob.arrayBuffer())); }
for (const [i, slide] of presentation.slides.items.entries()) {
  await writeBlob(`${draftDir}/slide-${String(i+1).padStart(2,"0")}.png`, await presentation.export({slide, format:"png", scale:1}));
}
await (await PresentationFile.exportPptx(presentation)).save(`${draftDir}/PRESENTATION-draft.pptx`);
console.log("draft created");
