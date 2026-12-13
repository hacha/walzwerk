# Walzwerk

![起動画面。上にオレンジの文字で WALZWERK、2本の鋼のロールとその間から出てくる光る帯、火花、下に TECHNO](../manual/img/screen-start.png "Walzwerk")

Walzwerk は、M-VAVE FM-1 のためのテクノのグルーヴボックスです。あなたと一緒に演奏します。パートを書き、音をステップ単位まで作り込むのはあなた。音楽を動かし続けるのは Walzwerk です。パートを入れたり抜いたりし、フレーズの区切りを付け、エフェクトをかけ、任せれば曲から曲へつないでセットまるごとを流します。11のトラック（キック、ベース、パーカッション、催眠的なライン、コード、持続するアトモス）と、まばらなミニマルや深く催眠的なものから、アシッド、ハードグルーヴ、インダストリアルまでの6つのスタイル。どこまで任せるかはあなた次第で、いつでも割って入れます。

![鳴っている HOME ページ。ヘッダーに曲名 GRV-03、モード MANUAL、テンポ 133。KICK から ATMOS までの11本のレーンで KICK が選ばれ、いくつかのステップがオレンジに光り、下に Energy 0、Space 50、Drive 30、Mode MANUAL の4つのノブ](../manual/img/screen-home.png "再生中の HOME")

これはバージョン {{VERSION}} です。ほかのファームウェアが保存したもの（プロジェクト、プリセット、サンプル）は読まないので、先にバックアップしてください。インストールは自己責任です。インストーラーで M-VAVE 純正のファームウェアに戻せます。

- [ブラウザで試す](../emu/)。音つきで、ここで鳴らせます。FM-1 と同じコードが動くので、FM-1 がなくてもかまいません。
- FM-1 を USB でつなぎ、Chrome か Edge から[インストール](../install/)します。
- [マニュアル](../manual/ja/)では、画面、操作、トラックとスタイル、モード、AUTO PLAY、エフェクトを説明しています。
- コマンドラインのインストーラーを使うなら、[{{PKG}} をダウンロード](../firmware/{{PKG}})して、ソースの中で `python3 base/tools/fm1_install.py {{PKG}}` を実行します。
- [ソース](https://github.com/hacha/walzwerk)は GPL-3.0-only です。fm1-base（MPL-2.0）と felucca-bsp の上に作られていて、どちらも Hügelton Instruments の Leo Kuroshita による Felucca に由来します。また、Charles Vestal による fm1-base のテンプレートから始まりました。画面の書体は Barlow Semi Condensed（SIL Open Font License 1.1）です。

M-VAVE と FM-1 はそれぞれの所有者の商標です。Walzwerk は M-VAVE とは関係ありません。
