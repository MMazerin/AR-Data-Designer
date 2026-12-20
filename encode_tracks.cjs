const sharp = require("sharp");
const assert = require("node:assert/strict");
(async () => {
    const buffers = [];
    for (let i=0; i<110; ++i) {
        const path = "TrackFrames/" + String(i).padStart(3,"0") + ".png";
        buffers.push(await sharp(path).removeAlpha().resize(720,405).raw().toBuffer());
    }
    await sharp(Buffer.concat(buffers), {
        raw: {width:720, height:405*110, pageHeight:405, channels:3}
    }).gif({delay:Array(110).fill(40),loop:0,effort:5,colours:128,keepDuplicateFrames:true}).toFile("Tracks.gif");
    const {pages, delay} = await sharp("Tracks.gif",{animated:true}).metadata();
    assert.equal(delay.reduce((sum,n)=>sum+n,0),4400);
    assert.ok(pages>45);
    console.log("Images / Frames",pages);
})().catch(err=>{console.error(err);process.exitCode=1});
