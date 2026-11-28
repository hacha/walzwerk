# Walzwerk — 音を作る

[目次](../MANUAL.ja.md) ・ 前: [SEQ](3-seq.md) ・ 次: [FX](5-fx.md) ・ [English](../en/4-sound.md)

EDIT、ENV、LFO、MIX では、ノブは選んでいるトラックのものです。白鍵は、選んでいるトラックをそのスケール（[ARP](6-arp.md) を参照）で鳴らします。8番目の白鍵が基音です。
ドラムのトラックでは、同じ音程の刻みで打音の高さが変わります。止まっているときも、何をしているか聞けます。

## EDIT

![EDIT 1 ページ。ATMOS トラック、上に揺れる線で音そのもの、その下に8つの音の値のバー。左の明るい4つが COLOR、MOTION、DRONE、RES、右の暗い4つが EDIT 2 の TUNE、SOURCE、DARK、GRIT で、COLOR のバーは設定した位置の細い印より短い。下に Color 61、Motion 8、Drone 74、Res 16 のノブ](../img/screen-edit1.png "EDIT 1")

EDIT は4つのノブのページが2つあり、トラックごとに8つの音の値があります。画面のいちばん上には、トラックが鳴らしている音そのものが、音に合わせて揺れる線で出ます。
その下に8つの値がすべて並びます。左に EDIT 1 の4つ、右に EDIT 2 の4つで、開いているページが明るく、もう一方は暗く表示されます。ノブで回せるのは明るい4つで、その数値はノブの下に出ます。

バーは、いま鳴っている値を示します。ステップのロック、LFO、手が値を動かすと、バーもいっしょに動き、設定した位置には細い印が残ります。
選ぶ種類の値（STAB の CHORD と VOICES、LOOP の OCTAVE、CLAP の BURSTS、ATMOS の TUNE: ドローンの2つ目の音で FIFTH、OCTAVE、FOURTH、SEVENTH、THIRD、UNISON）は、バーの代わりに選べる数だけ区切りが並びます。いま鳴っているものが光り、設定したものと違うときは、設定したものの下に線が出ます。
ノブを1段回すと1つ隣へ移ります（LOCK でも同じ）。名前はトラックごとに違います。

| トラック | EDIT 1 | EDIT 2 | ENV 2・ENV 3 の TARGET |
| --- | --- | --- | --- |
| KICK | TUNE, DRIVE, CLICK, TONE | HOLD, RUMBLE, DUCK, GRIT | PITCH, TONE, DRIVE |
| LOW | WAVE, CUTOFF, RES, DRIVE | FM, SUB, DETUNE, GLIDE | CUTOFF, PITCH, DRIVE |
| CLAP | TONE, SPREAD, BURSTS, DRIVE | SNARE, BODY, COLOR, ROOM | PITCH, TONE, DRIVE |
| HAT, OPEN, RIDE | TONE, METAL, RES, PITCH | BELL, DRIVE, SPREAD, GRIT | TONE, PITCH, DRIVE |
| TOM | TUNE, TONE, NOISE, DRIVE | LOWPASS, SPREAD, RING, GRIT | PITCH, LOWPASS, DRIVE |
| METAL | PITCH, RATIO, INDEX, NOISE | FILTER, RES, DRIVE, SPREAD | INDEX, PITCH, FILTER, DRIVE |
| LOOP | WAVE, CUTOFF, RES, DRIVE | DETUNE, OCTAVE, ACCENT, GLIDE | CUTOFF, PITCH, DRIVE |
| STAB | CHORD, CUTOFF, RES, DETUNE | VOICES, SPREAD, DRIVE, WAVE | CUTOFF, PITCH, DRIVE |
| ATMOS | COLOR, MOTION, DRONE, RES | TUNE, SOURCE, DARK, GRIT | COLOR, PITCH, DRONE |

ATMOS の SOURCE は、揺れる2つのフィルターに通すものです。0 ではノイズで風に、50 ではドローン自身のノコギリ波2つで声や響きに、75 ではノコギリ波を1音につき3つずつ少しずらして重ねたパッドに、100 では鐘のようなガラスの音になります。間では、隣り合う2つが混ざります。50 から右では、ドローンも同じ音でできています。ATMOS が鳴っている間に次のステップが来ると、音を始め直さずに音程だけが変わり、今の大きさのままふくらみ続けます。そのため、和音は途切れずに移ります。

## ENV

![ENV 2 ページ。LOW トラック、8分音符ひとつぶんの中に音の形、その上にカットオフの線とピッチの点線、右上にその名前。ノブの上に +2.6 OCT と CUTOFF、100 MS と 0.9 16THS、最初が光った3つの行き先、VEL の平らな形。下に Amount 51、Time 26、Target CUTOFF、Vel 0 のノブ](../img/screen-env.png "ENV 2")

ENV は3ページあり、ENV を押すたびに次のページへ移ります。どのページにも、トラックが鳴らす音の形を曲の時間の上に描きます。幅は音の長さに合わせて16分音符ひとつぶんから16小節までで、16分、拍、小節の区切りが入り、右上にその長さが出ます。
形の下のオレンジの印は音が消えるところで、トラックが鳴るたびに明るい縦線が形の上を走ります。

形の上には ENV 2 と ENV 3 の2つのエンベロープが重なります。ENV 2 は線、ENV 3 は点線です。どちらも AMOUNT の高さから始まり、TIME をかけて戻ります。それぞれが何を動かすかは右上に出ます。いま開いているページのものが明るくなります。

- **ENV 1。** ATTACK と DECAY はどのトラックも同じです。VEL は、ステップのベロシティでどれだけ音量が変わるかです。100 では弱いステップは小さく鳴り、0 ではどれも強いステップと同じ大きさで鳴ります。
- **ENV 2 と ENV 3。** 同じ働きの2つのエンベロープです。AMOUNT はどれだけ動かすか、TIME は戻るまでの時間、TARGET は何を動かすか（トラックごとの選択肢は上の表の右端の列）、VEL はステップのベロシティでどれだけ動く幅が変わるかです。VEL が 0 ならどの音も同じだけ、100 なら弱いステップほど少なく動きます。新しい曲では、ENV 2 はトラックの1つ目の選択肢、ENV 3 は2つ目を向いていて、ENV 3 の AMOUNT は 0 です。2つが同じものを動かすときは、足し合わされます。

ノブの上には、それぞれの意味が出ます。ATTACK、DECAY、TIME は長さで、ミリ秒か秒と、いまのテンポでの16分・拍・小節です（DECAY は音が鳴っている長さ）。AMOUNT はどれだけ動くかと何を動かすかで、ピッチやフィルターならオクターブ、DRIVE と DRONE なら足される量、KICK の TONE と METAL の INDEX なら音がどれだけ荒くなるかです。TARGET にはトラックの選択肢が並び、選んだものが光ります。VEL は、左の弱い音から右の強い音まで、ベロシティごとにどれだけかかるかの形です。

## LFO

![LFO ページ。HAT トラック、上に波形、下に Rate 8 BARS、Shape TRI、Dest TONE、Depth 10 のノブ](../img/screen-lfo.png "LFO")

選んでいるトラックにかける、音楽に合ったゆっくりした動きです。

- **K1 RATE。** 16分音符ひとつぶんから16小節まで。
- **K2 SHAPE。** SINE、TRI、DOWN、UP、SQUARE、RANDOM。
- **K3 DEST。** 行き先。TONE、DECAY、PITCH、LEVEL、PAN、ECHO、MOD、DRIVE。
- **K4 DEPTH。** かかる深さ。

## MIX

![MIX ページ。11のチャンネルが並んでレベルとメーターが見え、HAT が選ばれている。下に Level 50、Pan R15、Echo 5、Reverb 10 のノブ](../img/screen-mix.png "MIX")

11のチャンネルが、それぞれのメーターつきで並びます。ノブは選んでいるトラックのもので、トラックは ALGORITHM で選びます。黒鍵は FX と同じく、トラックのミュートと解除です。自分でミュートしたチャンネルは暗く、手がいま抜いているチャンネルは薄くなります。選んでいるトラックは上のオレンジの印で分かります。

- **K1 LEVEL。** 音量。
- **K2 PAN。** 定位。L、C、R。
- **K3 ECHO。** エコーへ送る量。
- **K4 REVERB。** リバーブへ送る量。

---

[目次](../MANUAL.ja.md) ・ 前: [SEQ](3-seq.md) ・ 次: [FX](5-fx.md) ・ [English](../en/4-sound.md)
