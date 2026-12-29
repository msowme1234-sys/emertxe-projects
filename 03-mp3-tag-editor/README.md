# MP3 Tag Reader and Editor

Views and edits MP3 ID3 tags: title, artist, album, year, genre and comment. Supply your own .mp3 file.

## Build and run

```bash
gcc *.c -o mp3tag
./mp3tag -v song.mp3
./mp3tag -e song.mp3 -t "New Title"
```
