#!/usr/bin/perl
# mac-install.command -- install the game data from your KISS Psycho Circus
# disc, on a Mac (to play the game with CrossOver, or another Wine).
#
#   Double-click it in Finder with the disc image in this folder (or the
#   one above it), or in Terminal:
#   ./mac-install.command <disc image>
#   ./mac-install.command --prepare   (prepares the retail files that you
#                                      copied here yourself)
#   ./mac-install.command --verify    (checks the retail files here)
#
# It does what linux-install.sh does: the comment at the start of that
# script tells which images it reads, and what the options do. This one
# needs only the Perl every Mac has (/usr/bin/perl, with its own modules:
# Compress::Raw::Zlib reads a .zip). The list of files, after this script's
# __END__, says for each one which bytes of the image it is
# (build/mkinstall.py).
use strict;
use warnings;
use Cwd qw(abs_path);
use File::Basename qw(basename dirname);
use File::Path qw(make_path);
use Digest::SHA;
use Compress::Raw::Zlib;

$| = 1;
my $ME = 'mac-install';
my $HERE = dirname(abs_path($0));
my $CHUNK = 1 << 20;
my @TEMPS;    # converted images, removed however the script ends

sub cleanup { unlink grep { -e } @TEMPS; @TEMPS = (); }
END { cleanup(); }
$SIG{INT} = $SIG{TERM} = $SIG{HUP} = sub { cleanup(); exit 1; };
sub fail { print STDERR "\n$ME: $_[0]\n"; cleanup(); exit 1; }

sub sha256_file {
    my $d = Digest::SHA->new(256);
    $d->addfile($_[0], 'b') or fail("$_[0]: cannot read it");
    return $d->hexdigest;
}

# The list: every line after __END__ and its marker line.
my @data;
{
    my $m = <DATA>;
    defined $m && $m =~ /^__\w+_INSTALL_DATA__\r?\n\z/
        or fail('the file list is missing from the script');
    while (my $l = <DATA>) {
        $l =~ s/\r?\n\z//;
        push @data, $l if $l ne '';
    }
    @data && $data[0] =~ /^\w+INSTALL 3\z/
        or fail('the file list is not one this script reads');
}

my $MODE = 'install';
if (@ARGV && $ARGV[0] =~ /^-/) {
    my $o = shift @ARGV;
    if ($o eq '--prepare') { $MODE = 'prepare'; }
    elsif ($o eq '--verify') { $MODE = 'verify'; }
    else { print STDERR "$ME: $o: not an option (--prepare, --verify, or the disc image)\n"; exit 2; }
    if (@ARGV) { print STDERR "$ME: $o takes no arguments\n"; exit 2; }
}

# --prepare: the name of each retail file (the list's F lines) as the game
# directory has it; a file or a directory that is here with other capitals
# gets that name.
sub names_in {
    opendir(my $dh, $_[0]) or return ();
    my @n = sort readdir $dh;
    closedir $dh;
    return @n;
}
sub prepare {
    my $renamed = 0;
    for (@data) {
        my @p = split / /;
        next if $p[0] ne 'F';
        my $d = $HERE;
        for my $part (split m{/}, $p[1]) {
            my @n = names_in($d);
            if (!grep { $_ eq $part } @n) {
                my ($same) = grep { lc $_ eq lc $part } @n;
                if (defined $same) {
                    rename("$d/$same", "$d/$part") or fail("$d/$same: cannot rename it");
                    print "$same: now $part\n";
                    $renamed++;
                }
            }
            $d .= "/$part";
        }
    }
    make_path("$HERE/Save");
    print "prepare: $renamed names changed.\n";
    return 1;
}

# --verify: RETAIL.sha256 lists the retail files.
sub verify {
    open my $fh, '<', "$HERE/RETAIL.sha256"
        or do { print STDERR "$ME: RETAIL.sha256 is not here\n"; return 0; };
    my ($ok, $miss, $diff) = (0, 0, 0);
    while (my $l = <$fh>) {
        my ($sum, $path) = $l =~ /^([0-9a-f]{64}) [ *](.+?)\r?\n?\z/ or next;
        if (!-f "$HERE/$path") { print "  MISSING    $path\n"; $miss++; }
        elsif (sha256_file("$HERE/$path") ne $sum) { print "  DIFFERENT  $path\n"; $diff++; }
        else { print "  OK         $path\n"; $ok++; }
    }
    close $fh;
    print "verify: $ok OK, $miss MISSING, $diff DIFFERENT\n";
    if ($miss + $diff) {
        print STDERR "Some retail files are not correct. docs/INSTALL.md (\"Manual install\") tells what to do.\n";
        return 0;
    }
    print "verify: all the retail files are correct.\n";
    return 1;
}

exit(prepare() ? 0 : 1) if $MODE eq 'prepare';
exit(verify() ? 0 : 1) if $MODE eq 'verify';

# The images: their sizes and checksums, and the sets the game installs
# from (a name, then its images).
my (%SIZE, %SHA, %NAME, %RAW, %HAVE, @SETS);
for (@data) {
    if (/^D (\S+) (\d+) (\S+) (.*)\z/) { ($SIZE{$1}, $SHA{$1}, $NAME{$1}) = ($2, $3, $4); }
    elsif (/^R (\S+) (\d+)\z/) { $RAW{$1} = $2; }
    elsif (/^S (\S+) (.*)\z/) { push @SETS, [$1, split / /, $2]; }
}

# Is there a set every image of which is found?
sub complete {
    SET: for my $s (@SETS) {
        my (undef, @ids) = @$s;
        $HAVE{$_} or next SET for @ids;
        return 1;
    }
    return 0;
}

# A .zip's members from its central directory: (name, method, packed size,
# size, offset of the local header) of each. Not zip64: redump's discs fit.
sub zip_members {
    my ($path) = @_;
    open my $fh, '<:raw', $path or return ();
    my $len = -s $fh;
    my $tail = $len < 65557 ? $len : 65557;
    sysseek($fh, $len - $tail, 0);
    sysread($fh, my $buf, $tail);
    my $at = rindex($buf, "PK\x05\x06");
    return () if $at < 0 || length($buf) - $at < 22;
    my ($count, $cdsize, $cdoff) = unpack('x10 v V V', substr($buf, $at, 22));
    sysseek($fh, $cdoff, 0);
    (sysread($fh, my $cd, $cdsize) // -1) == $cdsize or return ();
    my (@m, $p);
    $p = 0;
    for (1 .. $count) {
        last if substr($cd, $p, 4) ne "PK\x01\x02";
        my ($method, $packed, $size, $nlen, $xlen, $clen, $local) =
            unpack('x10 v x8 V V v v v x8 V', substr($cd, $p, 46));
        push @m, [substr($cd, $p + 46, $nlen), $method, $packed, $size, $local];
        $p += 46 + $nlen + $xlen + $clen;
    }
    close $fh;
    return @m;
}

# The one .bin of a .zip, or undef (then the .zip is not a disc).
sub zip_bin {
    my @bins = grep { $_->[0] =~ /\.bin\z/i } zip_members($_[0]);
    return @bins == 1 ? $bins[0] : undef;
}

# A redump image's raw (2352-byte sector) size: a .bin's, or a .zip's .bin's.
sub raw_size {
    my ($f) = @_;
    if ($f =~ /\.zip\z/i) { my $b = zip_bin($f); return $b ? $b->[3] : 0; }
    return -s $f;
}

# A reader of a redump image's raw bytes: a code ref giving up to n bytes
# (fewer only at the end).
sub raw_reader {
    my ($f) = @_;
    open my $fh, '<:raw', $f or fail("$f: cannot read it");
    if ($f !~ /\.zip\z/i) {
        return sub { my $n = sysread($fh, my $b, $_[0]); defined $n or fail("$f: a read error"); $b };
    }
    my $m = zip_bin($f) or fail("$f: not one .bin in it");
    my ($name, $method, $packed, undef, $local) = @$m;
    sysseek($fh, $local, 0);
    my $h;
    (sysread($fh, $h, 30) // 0) == 30 && substr($h, 0, 4) eq "PK\x03\x04" or fail("$f: a damaged .zip");
    my ($nlen, $xlen) = unpack('x26 v v', $h);
    sysseek($fh, $local + 30 + $nlen + $xlen, 0);
    my $left = $packed;
    my $inf;
    if ($method == 8) {
        ($inf) = Compress::Raw::Zlib::Inflate->new(-WindowBits => -MAX_WBITS, -Bufsize => 1 << 20);
        $inf or fail("$f: cannot inflate it");
    } elsif ($method != 0) {
        fail("$f: $name is compressed in a way this script cannot read (method $method)");
    }
    my $out = '';
    return sub {
        my ($want) = @_;
        while (length($out) < $want && $left > 0) {
            my $n = sysread($fh, my $b, $left < $CHUNK ? $left : $CHUNK);
            defined $n && $n > 0 or fail("$f: the .zip ended early");
            $left -= $n;
            if ($inf) {
                my $st = $inf->inflate($b, my $o);
                $st == Z_OK || $st == Z_STREAM_END or fail("$f: a damaged .zip ($st)");
                $out .= $o;
            } else { $out .= $b; }
        }
        return substr($out, 0, $want, '');
    };
}

# The .iso of a redump image: the 2048 bytes of user data of each sector,
# after the 16-byte sync and header (MODE1: the Europe disc), or also the
# 8-byte subheader of MODE2 (the USA disc), the track's mode as its first
# sector's header gives it.
sub convert {
    my ($f, $to) = @_;
    my $read = raw_reader($f);
    open my $out, '>:raw', $to or fail("$to: cannot write it");
    my ($S, $k) = (2352, undef);
    while (1) {
        my $buf = $read->($S * 512);
        last if $buf eq '';
        length($buf) % $S == 0 or fail(basename($f) . ': not whole 2352-byte sectors');
        $k //= ord(substr($buf, 15, 1)) == 2 ? 24 : 16;
        my $o = '';
        for (my $i = 0; $i < length($buf); $i += $S) { $o .= substr($buf, $i + $k, 2048); }
        print $out $o or fail("$to: cannot write it (is the disk full?)");
    }
    close $out or fail("$to: cannot write it (is the disk full?)");
}

# take(file, label): which image a file is, if any (by size, then SHA-256).
sub take {
    my ($f, $label) = @_;
    my $size = -s $f;
    my $sum;
    for my $id (sort keys %SIZE) {
        next if $HAVE{$id} || $size != $SIZE{$id};
        if (!defined $sum) {
            print "checking $label ...\n";
            $sum = sha256_file($f);
        }
        if ($sum eq $SHA{$id}) {
            $HAVE{$id} = $f;
            print "  $NAME{$id}\n";
            return 1;
        }
    }
    print "  the size of an image, but not its contents (a bad copy?)\n" if defined $sum;
    return 0;
}

my @candidates = @ARGV;
if (!@candidates) {
    # .iso first: one is used as it is, the others need converting.
    for my $ext ('iso', 'bin', 'zip') {
        for my $dir ($HERE, dirname($HERE)) {
            opendir(my $dh, $dir) or next;
            push @candidates, map { "$dir/$_" } sort grep { /\.\Q$ext\E\z/i && -f "$dir/$_" } readdir $dh;
            closedir $dh;
        }
    }
}
for my $f (@candidates) {
    last if complete();
    -f $f or fail("$f: no such file");
    my $label = basename($f);
    if ($f =~ /\.cue\z/i) {
        open my $fh, '<', $f or fail("$f: cannot read it");
        my $cue = do { local $/; <$fh> };
        close $fh;
        my ($bin) = $cue =~ /^\s*FILE\s*"([^"]+)"/m;
        if (!defined $bin || $cue !~ /TRACK\s*01\s*MODE[12]\/2352/i) {
            print "  $label: not a one-track MODE1/2352 or MODE2/2352 cue sheet; skipped\n";
            next;
        }
        $f = dirname($f) . "/$bin";
        -f $f or fail("$label names $bin, which is not beside it");
    }
    if ($f =~ /\.(cue|bin|zip)\z/i) {
        my $size = raw_size($f);
        for my $id (sort keys %RAW) {
            next if $HAVE{$id} || $size != $RAW{$id};
            my $tmp = "$HERE/.disc-" . scalar(@TEMPS) . ".iso.part";
            push @TEMPS, $tmp;
            print "converting $label to an .iso ...\n";
            convert($f, $tmp);
            take($tmp, "$label (converted)") or unlink $tmp;
            last;
        }
    } else {
        take($f, $label);
    }
}
if (!complete()) {
    print STDERR "$ME: one of these discs is needed, and none was found:\n";
    for my $s (@SETS) {
        my ($name, @ids) = @$s;
        print STDERR "  $name:\n";
        for my $id (@ids) {
            if ($HAVE{$id}) { print STDERR "    found:   $NAME{$id}\n"; }
            else { print STDERR "    missing: $NAME{$id} ($SIZE{$id} bytes, SHA-256 $SHA{$id})\n"; }
        }
    }
    print STDERR "  (a disc as an .iso, or redump's .bin/.cue or .zip of it)\n",
                 "\nPut it in this folder and run it again, or give it to it in Terminal:\n",
                 "./mac-install.command kiss.zip\n";
    exit 1;
}

# The files: each is written beside its place, checked and moved there.
sub ok {   # ok(path, size, sha): is the file there, and right?
    my ($p, $size, $sha) = @_;
    return -f $p && -s $p == $size && sha256_file($p) eq $sha;
}
my (%ways, %streams, $vid);
my ($written, $kept) = (0, 0);
for (@data) {
    my @p = split / /;
    if ($p[0] eq 'V') { $vid = $p[1]; }    # a retail file, and (W) where it is
    elsif ($p[0] eq 'W') {
        my @r = split /:/, $p[2];
        $ways{$vid} = \@r if $HAVE{$r[0]} && !$ways{$vid};
    } elsif ($p[0] eq 'F') {
        my ($name, $size, $sha) = @p[1 .. 3];
        my $dest = "$HERE/$name";
        my $part = "$dest.part";
        if (ok($dest, $size, $sha)) { $kept++; next; }
        print "$name\n";
        my ($id, $off, $n) = @{$ways{$p[5]}};
        if (!$streams{$id}) { open($streams{$id}, '<:raw', $HAVE{$id}) or fail("$HAVE{$id}: cannot read it"); }
        sysseek($streams{$id}, $off, 0) or fail("$HAVE{$id}: cannot seek");
        make_path(dirname($dest));
        open(my $out, '>:raw', $part) or fail("$part: cannot write it");
        while ($n > 0) {
            my $got = sysread($streams{$id}, my $b, $n < $CHUNK ? $n : $CHUNK);
            defined $got && $got > 0 or fail("$HAVE{$id} ended early");
            print $out $b or fail("$part: cannot write it (is the disk full?)");
            $n -= $got;
        }
        close $out or fail("$part: cannot write it (is the disk full?)");
        if (!ok($part, $size, $sha)) {
            unlink $part;
            fail("$name came out wrong (a disk error?); the files before it are in place");
        }
        rename($part, $dest) or fail("$dest: cannot move it into place");
        $written++;
    }
}
close $_ for values %streams;
cleanup();                    # the converted images: not needed now
print "\ncopied: $written files written, $kept already in place.\n";
# Then the same steps as the manual install: --prepare, then --verify.
print "preparing ...\n";
prepare() or fail('could not prepare the files');
print "verifying ...\n";
verify() or fail('the retail files are not correct');
print "\ndone.\n",
      "Play in CrossOver (or another Wine): run psycho.exe (the modern build)\n",
      "or windows-run.bat in this folder.\n";
exit 0;
__END__
