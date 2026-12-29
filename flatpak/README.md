Build
```sh
flatpak-builder --force-clean --user --install-deps-from=flathub --repo=repo --install builddir io.github.sonicnext_dev.marathonrecomp.json
```

Legacy of Solaris port
```sh
# Separate app (own ID, own config/mods/saves); reads the game files from
# ~/.var/app/io.github.sonicnext_dev.marathonrecomp/data/MarathonRecomp.
flatpak-builder --force-clean --user --install-deps-from=flathub --repo=repo --install builddir io.github.lost_legacy_team.SonicLegacyOfSolaris.json
```

Bundle
```sh
flatpak build-bundle repo io.github.sonicnext_dev.marathonrecomp.flatpak io.github.sonicnext_dev.marathonrecomp --runtime-repo=https://flathub.org/repo/flathub.flatpakrepo
```

