"""One-off: write batch 2 translations (scene ID03980 + save/load/system menus) into strings.csv."""
import csv, os

D = {}
D["ID03980"] = [
 "No way...",
 "This place was supposed to be safe...",
 "......",
 "Hey, this is way too weird!",
 "Let's find your father and mother, Sigma,",
 "and ask them what happened.",
 "It's no use.",
 "Huh?",
 "Look closely.",
 "Ah...",
 "The great clock...",
 "Ah! Ah...",
 "N-no way... This... This can't be...",
 "The seal our clan has guarded for ages...",
 "Even the great clock has been destroyed...",
 "......",
 "So that's why the $c02Ouma$c00 got out...",
 "No, something like this... My parents...",
 "With the Wielders here, this can't happen.",
 "What is... going on...",
 "Is everyone gone?",
 "What's happening...",
 "What's that light...?",
 "What?!",
 "Sigma, try investigating with your Sound.",
 "A Sound Probe, huh...",
 "Yeah, let's try it.",
 "Sigma can draw Echoes from things with Sound.",
 "This is called a Sound Probe.",
 "$c01You can now pick Sound Probe in the Menu.$c00",
 "Choose Sound Probe, then touch to examine.",
 "$c01Sound Probe was added to the Glossary.$c00",
 "Is space being warped?",
 "Ngh! It's pulling us in?!",
 'Obtained the "Warped Space" Echo!',
 "Wh-what?! What?!",
 "The hall disappeared!",
 "H-hey, Sigma! Where are we?!",
 "I don't know...",
 "All right, let's try deducing.",
 "Our Echoes should let us make a Deduction.",
 "$c01You can now pick Deduction in the Menu.$c00",
 "The Deduction screen also lists your Echoes.",
 "Use Deduction in the Menu to solve mysteries.",
 "$c01Deduction was added to the Glossary.$c00",
 "This is...",
 "The Rift of Time...",
 "The Rift of Time.",
 "? The Rift... of Time...?",
 "A world between moments, cut off from time.",
 "A world of elements outside of time itself...",
 "Huh????",
 "Simply put, a world where time has stopped...",
 "That should be close enough.",
 "Okay. But there's nothing here...",
 "That's because what lets us perceive a world,",
 '"Time," hasn\'t been set here.',
 "Hmm...",
 "Neon.",
 "Hm?",
 "Remember what the butler said at the door?",
 "Yeah, he acted like he didn't know us.",
 "That wasn't weird.",
 "Not in the world he lives in.",
 "Huh?",
 "In the world he was born into,",
 "there have been no Wielders for 50 years,",
 "and of course, he's never met me.",
 "What do you mean?",
 "In other words, the past...",
 "has been rewritten.",
 "...?",
 "!? The past...??",
 "Wh-what's been changed?!",
 "From all this, there's only one conclusion...",
 "The Kurogami clan...",
 "No, all the Wielders have been $c02annihilated$c00.",
 "$c02Annihilated$c00...?!",
 "N-no way...",
 "B-but, Sigma...",
 "Rewriting time isn't easy to do.",
 "Right. Very few people could do this.",
 "People like us... Kurogami or Tsukuyumi...",
 "Ah! I remember!",
 "A secret art handed down in our two clans...",
 "Using the sealed Rift to reach other times:",
 "The Time Weaving Rite!",
 "Someone broke the seal and wove time here.",
 "Someone... from our clans...?",
 "......",
 "Anyway...",
 "In the past this Rift connects to,",
 "let's find out what really happened.",
 "O-okay.",
 "First, we must stabilize time here.",
 "Stabilize time?",
 "That's Time Weaving, isn't it?",
 "W-we can't do that!",
 "For a spell that big,",
 "we'd need a really strong Divine Spirit...",
 "Neon, what Divine Spirits are in this Rift?",
 "Can you make new Spell Cards here?",
 "......?",
 "...Oh!",
 "Yeah, there are a few strong ones.",
 "I'll try.",
 "I, in the name of Tsukuyumi, call upon you.",
 "By ancient pact, lend these cards your power.",
 "Spirit Seal!!",
 "I wasn't prepared, so this is all for now.",
 "Let's use those cards to stabilize time.",
 "Okay!",
 "Time Weaving... The time is twelve o'clock?",
 "It was our first time, but it worked!",
 "I guess.",
 "But we only traced a path someone else made",
 "and stabilized time, that's all.",
 "Doing it from scratch wouldn't be this easy.",
 "Right. It's our clans' greatest secret.",
 "Yeah.",
 "!?",
 "Is this... the past we're seeing?",
 "Yes, a Replay of Time. And this is...",
 "the first scream of a twisted world...",
 'Obtained the "Ruined Manor" Echo!',
 'Obtained the "Warped Space" Echo!',
]

hours = {6 + i: f"Hour {i + 1}" for i in range(24)}
chapters = {30: "Prelude", 31: "Mvt. I", 32: "Mvt. II", 33: "Mvt. III", 34: "Mvt. IV",
            35: "Mvt. V", 36: "Mvt. VI", 37: "Mvt. III-B", 38: "Death Mvt.", 40: "1F", 41: "2F"}
D["ID04695"] = {2: "Choose a slot to save to.", 3: "Save here?", 4: "Saving...", 5: "Save complete.",
                **hours, **chapters}
D["ID04703"] = {2: "Load which data?", 3: "Load this data?", 4: "Loading...", 5: "Load complete.",
                **hours, **chapters}
err = {0: "Data is corrupted.", 1: "No data.",
       13: "Couldn't read the data.\\nTurn the power off and\\nreinsert the Game Card.",
       14: "Couldn't write the data.\\nTurn the power off and\\nreinsert the Game Card."}
D["ID04697"] = dict(err)
D["ID04705"] = dict(err)
D["ID03966"] = {0: "Select an item."}
D["ID04388"] = {0: "Select an item.", 1: "Data is corrupted.", 2: "No data."}
PLACES = {
 "エリア名": "Area Name", "クリアセーブ": "Clear Save", "ハネノバシ車両": "Hanenobashi Car",
 "マロウドの車両": "Guest Car", "七賢の間": "Seven Sages", "八紘の間": "Eight Realms",
 "命脈の厨": "Lifeline Kitchen", "夕月の間": "Moonlit Room", "大時計の間": "Clock Room",
 "天道の間": "Heaven's Way", "寛ぎの居間": "Lounge", "消閑の娯楽室": "Rec Room",
 "清浄の庭": "Pure Garden", "稀人の間": "Visitor's Room", "終極への道": "Road to the End",
 "絡繰りの間": "Clockwork Room", "綺羅の間": "Splendor Room", "繕いの間": "Mending Room",
 "雪白の間": "White Room", "香散草の間": "Herb Room", "黒上の館ホーム": "Manor Platform",
 "１Ｆ通路西": "1F West Passage",
 "館の回廊　北": "Manor Hall N", "館の回廊　北東": "Manor Hall NE", "館の回廊　北西": "Manor Hall NW",
 "館の回廊　南": "Manor Hall S", "館の回廊　南東": "Manor Hall SE", "館の回廊　南西": "Manor Hall SW",
 "館の回廊　東": "Manor Hall E", "館の回廊　西": "Manor Hall W",
}

path = os.path.join(os.path.dirname(__file__), "strings.csv")
rows = list(csv.DictReader(open(path, encoding="utf-8")))
n = 0
for r in rows:
    f, i = r["File"], int(r["Index"])
    en = None
    if f == "ID03980":
        en = D[f][i]
    elif f in D and i in D[f]:
        en = D[f][i]
    elif f == "ID04700" and r["Japanese"] in PLACES:
        en = PLACES[r["Japanese"]]
    if en is not None:
        r["English"] = en
        r["Notes"] = "batch 2"
        n += 1
with open(path, "w", encoding="utf-8", newline="") as fh:
    w = csv.DictWriter(fh, fieldnames=list(rows[0].keys()))
    w.writeheader()
    w.writerows(rows)
print("updated", n, "rows")
