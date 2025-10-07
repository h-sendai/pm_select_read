# pm_select_read

PSDモジュールを複数select(2)で読む習作。2008年ごろ書いたもの。
最近のコンパイラでもコンパイル可能なように修正などしてある。
（gcc 10およびそれ以降は``-fno-common``になってmultiple definitionエラー
になっていたのを修正。gcc 9およびそれ以前は``-fcommon``だったのでコンパイル
可能だった)

