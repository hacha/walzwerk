# Walzwerk — 音を作る

[目次](../MANUAL.ja.md) ・ 前: [SEQ](3-seq.md) ・ 次: [FX](5-fx.md) ・ [English](../en/4-sound.md)

EDIT、ENV、LFO、MIX では、ノブは選んでいるトラックのものです。白鍵は、選んでいるトラックをそのスケール（[ARP](6-arp.md) を参照）で鳴らします。8番目の白鍵が基音です。ドラムのトラックでは、白鍵が同じ刻みで打音の高さを変えます。止まっているときも、何をしているか聞けます。

## ひとつのステップの値

EDIT、ENV、LFO、MIX では、SELECT で選んでいるトラックのステップをひとつ選び、そのステップだけの値（ロック）をノブで決められます。

SELECT のいちばん左は ALL です。ステップは出ず、ノブはこれまでどおりトラック自身の値を変えます。右へ回すと、ステップ 1、2、3…と、トラックの最後のステップまで選べます。速く回すほど、1目盛りで大きく動きます。ステップ 1 より左へ回すと ALL に戻ります。ほかのページを開いたり、ほかのトラックを選んだりしても、ALL に戻ります。

ステップを選んでいる間は、ノブの上の行に STEP とその番号（STEP 5 など）が出ます。MIX 以外のページでは、そのステップを含む16ステップの列も、トラック名の右に出ます。選んだステップは明るく、ノートのあるステップは光り、そのページの値のどれかがロックされているステップには上に印が、鳴っているステップには下に短い線が付きます。

ノブは、そのステップの値を決めます。値はトラックの値から始まり、トラック自身の値はそのままです。絵も値も、そのステップが鳴るときの姿を示します。そのステップでロックされていない値は、トラックの値なので灰色です。回すと、そのステップでロックされてオレンジになります。

ロックは、トラックの LOCK のレーンのひとつに入ります（[LOCK](3-seq.md) のページや REC と同じレーンです）。その値をすでにロックしているレーンに、なければ何もロックしていない最初のレーンに入ります。トラックがロックできる値は4つまでで、5つめを回すと LOCKS FULL (4) と出て、何も変わりません。ロックを外すには、ステップを選んだまま REC を押し続けます。そのステップにある、このページの値のロックが外れます（ステップを選んでいないときに REC を押し続けると、トラックのロックがすべて消えます）。LOCK のページでロックされたステップの白鍵を押しても外れます。書き込むために REC を軽く押すと、SELECT は ALL に戻り、回したノブが書き込まれます。

白鍵は、これまでどおり、トラックの音を鳴らします。

## EDIT

![EDIT 1 ページ。STAB トラック、上に揺れる線で音そのもの。その下、ノブごとに絵が並ぶ。2オクターブの鍵盤に光る和音の4つの音、CUTOFF と RES にまたがるフィルターの曲線（下に 1.2 KHZ と +3 DB、設定した位置の薄い曲線）、DETUNE の2つの発振器のうねり。下に Chord SUS、Cutoff 40、Res 34、Detune 30 のノブ](../img/screen-edit1.png "EDIT 1")

EDIT は4つのノブのページが2つあり、トラックごとに8つの音の値があります。画面のいちばん上には、トラックが鳴らしている音そのものが、音に合わせて揺れる線で出ます。その下には、ノブごとに、そのノブが音をどう変えるかの絵が出ます。

- **フィルター**（CUTOFF、CLAP とハット類の TONE、ATMOS の COLOR、FILTER、LOWPASS、DARK）。左が低い音、右が高い音の曲線で、下に周波数が出ます。RES が隣のノブなら曲線は2つにまたがり、RES の下に山の高さが出ます。RES が離れているときは、RES には山だけの絵が出ます。
- **WAVE。** 波形の1周期ぶん。SUB は、その1オクターブ下の波を足した形です。DETUNE は、ずらした2つの発振器のゆっくりしたうねりで、実際より大きく描きます。FM、KICK と TOM の TONE、METAL の INDEX は、もう一方の波に揺さぶられて曲がった波形です。
- **DRIVE と、KICK・TOM の GRIT。** 音の曲げ方です。横が入る音、縦が出る音です。HAT、OPEN、RIDE の GRIT は粗くなった波形、ATMOS の GRIT はパチパチという音の多さです。
- **音程**（KICK と TOM の TUNE、METAL の PITCH）。音名と周波数です。
- **倍音。** ハット類の PITCH は、6つの音（と BELL の音）を低い方から高い方へ並べ、下に何倍に上げ下げしているかが出ます。METAL の RATIO は、元の音とそのまわりの音で、下にその比が出ます。
- **STAB の CHORD。** 2オクターブの鍵盤の上で、根音から和音の音が光ります。光るのは VOICES が鳴らす数だけで、VOICES にはその数が出ます。
- **SPREAD。** 鳴るたびに、トラックの定位から左右へどれだけ散らばるかです。CLAP の SPREAD と BURSTS は、最初の8分の1秒に連なる音の粒です。
- **そのほかの選ぶ値**（LOOP の OCTAVE、ATMOS の TUNE）。選べる数だけ区切りが並び、いま鳴っているものが光ります。
- **音の出だしと尾。** KICK の CLICK（最初の30ミリ秒）、HOLD（最初の0.6秒）、RUMBLE（キックのあとの低いにじみ）。CLAP の SNARE（ノイズの下の音）、BODY（その音の高さ。下に周波数）、ROOM（最初の0.6秒）。TOM の RING。ハット類の BELL（元の音の上に重なる鐘の音）。
- **ノイズ。** TOM と METAL の NOISE、ハット類の METAL は、音にどれだけノイズが混ざるかです。CLAP の COLOR は、ノイズの低い方から高い方までで、どれだけ明るいかです。
- **GLIDE。** 音程が上がってまた下がるときのすべり方で、下にかかる時間が出ます。
- **DUCK。** キックが2回鳴る間に、ほかのトラックがどれだけ沈むかです。**LOOP の ACCENT。** アクセントのついた音と、ほかの音の差です。
- **ATMOS。** MOTION は10秒の間に音がどう揺れるか（下に、ひと揺れにかかる時間）。DRONE は空気の音の下の低い音。SOURCE は波形で、ノイズからノコギリ波、パッド、ガラスへ（下にどれか）。

絵は音といっしょに動きます。ステップのロック、LFO、手が値を動かすと絵もついて動き、設定した位置には薄い絵が残ります。選ぶ種類の値（STAB の CHORD と VOICES、LOOP の OCTAVE、CLAP の BURSTS、ATMOS の TUNE: ドローンの2つ目の音で FIFTH、OCTAVE、FOURTH、SEVENTH、THIRD、UNISON）は、ノブを1段回すと1つ隣へ移ります（LOCK でも同じ）。名前はトラックごとに違います。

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

ATMOS の SOURCE は、揺れる2つのフィルターに通すものです。0 ではノイズで風に、50 ではドローン自身のノコギリ波2つで声や響きに、75 ではノコギリ波を1音につき3つずつ少しずらして重ねたパッドに、100 では鐘のようなガラスの音になります。間では、隣り合う2つが混ざります。50 から右では、ドローンも同じ音でできています。ATMOS が鳴っている間に次のステップが来ると、音を始め直さずに音程だけが変わり、いまの大きさのままふくらみ続けます。そのため、和音は途切れずに移ります。

## ENV

![ENV 2 ページ。LOW トラック、8分音符ひとつぶんの中に音の形、その上で上がってから下がるカットオフの線とピッチの点線。右上に LEVEL、CUTOFF、PITCH の見出し。ノブの上に 19 MS と 0.2 16THS、119 MS と 1.1 16THS、+2.6 OCT、最初が光った3つの行き先。下に Attack 25、Decay 26、Amount 51、Target CUTOFF のノブ](../img/screen-env.png "ENV 2")

ENV は3ページあり、ENV をもう一度押すか、OCT- か OCT+ を押すと次のページへ移ります。どのページも K1 が ATTACK、K2 が DECAY です。どのページにも、トラックが鳴らす音の形を曲の時間の上に描きます。幅は音の長さに合わせて16分音符ひとつぶんから16小節までで、16分、拍、小節の区切りが入り、右上にその長さが出ます。音が長くなったり短くなったりすると、幅はなめらかに広がり、縮みます。形の下のオレンジの印は音が消えるところで、トラックが鳴るたびに明るい縦線が形の上を走ります。

塗られた形が音量で、これが ENV 1 です。その上に ENV 2 の線と ENV 3 の点線が重なります。どちらも ATTACK をかけて AMOUNT の高さまで上がり、DECAY をかけて戻ります。右上の見出しには、LEVEL と、ENV 2・ENV 3 が動かすものの名前が出ます。いま開いているページのものが明るくなります。

- **ENV 1。** 音量です。ATTACK と DECAY はどのトラックも同じです。音の大きさはステップのベロシティで決まります。TARGET はいつも LEVEL なので、灰色で、回しても変わりません。
- **ENV 2 と ENV 3。** 同じ働きの2つのエンベロープです。ATTACK は上がりきるまでの時間（0 なら最初から一番上）、DECAY は戻るまでの時間、AMOUNT はどれだけ動かすか、TARGET は何を動かすか（トラックごとの選択肢は上の表の右端の列）です。新しい曲では、ENV 2 はトラックの1つ目の選択肢、ENV 3 は2つ目を向いていて、ENV 3 の AMOUNT は 0 です。2つが同じものを動かすときは、足し合わされます。

ノブの上には、それぞれの意味が出ます。ATTACK と DECAY は長さで、ミリ秒か秒と、いまのテンポでの16分・拍・小節です（DECAY は形全体の長さ）。AMOUNT はどれだけ動くかと何を動かすかで、ピッチやフィルターならオクターブ、DRIVE と DRONE なら足される量、KICK の TONE と METAL の INDEX なら音がどれだけ荒くなるかです。TARGET にはトラックの選択肢が並び、選んだものが光ります。

## LFO

![LFO 1 ページ。HAT トラック、上に波形、下に Rate 8 BARS、Shape TRI、Dest TONE、Depth 10 のノブ](../img/screen-lfo.png "LFO 1")

選んでいるトラックにかける、音楽に合ったゆっくりした動きです。LFO ボタンで LFO 1 が開き、もう一度押すか OCT- か OCT+ を押すと LFO 2 になります。

- **K1 RATE。** 16分音符ひとつぶんから16小節まで。
- **K2 SHAPE。** SINE、TRI、DOWN、UP、SQUARE、RANDOM。
- **K3 DEST。** 行き先。TONE、DECAY、PITCH、LEVEL、PAN、DELAY、MOD、DRIVE、REVERB、RES、WAVE。REVERB は、DELAY と同じように、MIX で決めたトラックのリバーブの送りから上へ揺らします。RES はフィルターのレゾナンスで、フィルターのあるトラック（LOW、HAT、OPEN、RIDE、METAL、LOOP、STAB、ATMOS）だけにかかります。WAVE は LOW、LOOP、STAB で音の波形を動かします。METAL では同じ場所が INDEX と表示され、FM の音の明るさを動かします。DEST を回すと、そのトラックにない行き先は飛ばされます。ゲージでは、そうした場所は短い横線で出ます。
- **K4 DEPTH。** かかる深さ。

![LFO 2 ページ。HAT トラック、上に LFO 2 の矩形波と、灰色の点線の LFO 1 の波。下に Rate 1/2、Shape SQUARE、Dest LEVEL、Depth 40 のノブ](../img/screen-lfo2.png "LFO 2")

LFO 2 には LFO 1 と同じ4つのノブと選択肢があり、LFO 1 と同じく選んでいるトラックにかかります。新しい曲の LFO 2 は DEPTH 0 で、止まっています。2つの LFO が同じ DEST に向かうと、動きは足し合わされます。それぞれのページには、そのページの LFO の波が出ます。もう一方の LFO が動いているとき（DEPTH が 0 より上）は、その波も灰色の点線で出ます。LFO 2 の値も、ほかと同じようにロックできます（[LOCK](3-seq.md) では LFO2 RATE、LFO2 SHP、LFO2 DEST、LFO2 DPT）。曲といっしょに保存されます。

## MIX

![MIX ページ。11のチャンネルが並んでレベルとメーターが見え、HAT が選ばれている。下に Level 50、Pan R15、Delay 5、Reverb 10 のノブ](../img/screen-mix.png "MIX")

SEL を押すと MIX です。11のチャンネルが、それぞれのメーターつきで並びます。チャンネルは LEVEL の線より上が暗くなるので、音量が高さで分かります。ノブは選んでいるトラックのものです。黒鍵でトラックを選び、選んでいるトラックの黒鍵をもう一度押すとミュートと解除になります。選んでいるトラックの黒鍵は拍に合わせて明滅し、ほかのトラックの黒鍵はミュートしていなければ光ります。自分でミュートしたチャンネルは暗く、手がいま抜いているチャンネルは薄くなります。選んでいるトラックは上のオレンジの印で分かります。

- **K1 LEVEL。** 音量。
- **K2 PAN。** 定位。L、C、R。
- **K3 DELAY。** ディレイへ送る量。
- **K4 REVERB。** リバーブへ送る量。

---

[目次](../MANUAL.ja.md) ・ 前: [SEQ](3-seq.md) ・ 次: [FX](5-fx.md) ・ [English](../en/4-sound.md)
