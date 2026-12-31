/**
 * The drawn pets: WebP layers on one square canvas, made by tools/pet-lab (python3 export.py).
 * Vite gives each file its final URL, so they work under a base path and inside the Android app.
 */
const files = import.meta.glob<string>('../../assets/pet/*/*.webp', {
  eager: true,
  query: '?url',
  import: 'default',
});

/** The species that have drawings; the others are still emoji. */
export const DRAWN_PETS = ['tiger', 'unicorn'] as const;
export type DrawnSpecies = (typeof DRAWN_PETS)[number];

export function petLayer(species: DrawnSpecies, name: string): string {
  return files[`../../assets/pet/${species}/${name}.webp`];
}

/** The foods are the same for everyone, and kept with the tiger's drawings. */
export const foodImage = (name: string) => petLayer('tiger', name);

export const PET_AGES = ['cub', 'teen', 'adult', 'legend'] as const;
