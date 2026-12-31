#!/usr/bin/env bash
# Run ./make-readme.sh with PHP CLI (7.3+) and Pandoc installed.
set -euo pipefail
cd -- "$(dirname -- "$0")"

# Publish only after both PHP and Pandoc have succeeded.
tmp=$(mktemp README.md.XXXXXX)
trap 'rm -f -- "$tmp"' EXIT
echo '<!-- Edit progdesc.php and run ./make-readme.sh (PHP CLI and Pandoc) to regenerate this file. -->' > "$tmp"

php8.6 <<'PHP' | pandoc --from=html --to=gfm --wrap=none >> "$tmp"
<?php
define('QBC_PROGDESC_ONLY', true);
require './progdesc.php';

echo '<h1>', htmlspecialchars("$progname - $title"), "</h1>\n";
foreach ($text as $key => $body)
{
    // In progdesc.php the numbered prefix encodes the heading depth.
    [$prefix, $heading] = explode(' ', $key, 2);
    $level = 1 + substr_count($prefix, '.');
    echo "<h$level>", htmlspecialchars($heading), "</h$level>\n", $body, "\n";
}
PHP

chmod 644 "$tmp"
mv -f -- "$tmp" README.md
