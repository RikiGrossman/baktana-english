import type { CSSProperties } from 'react';
import { PET_AGES, petLayer, type DrawnSpecies } from './pet-layers';

interface Props {
  species: DrawnSpecies;
  stage: number;
  /** Worn accessory ids, by the slot they sit in. */
  neck?: string;
  face?: string;
  head?: string;
  outfit?: string;
  /** A small picture: no blinking or moving. */
  still?: boolean;
  /** Play the hatching once. */
  hatching?: boolean;
}

/** Where the head turns (the neck) and the mouth is, in % of the canvas, for each age. */
const PIVOTS: Record<DrawnSpecies, { neck: number; mouth: number }[]> = {
  tiger: [
    { neck: 52, mouth: 45 },
    { neck: 46, mouth: 38 },
    { neck: 42, mouth: 34 },
    { neck: 44, mouth: 36 },
  ],
  unicorn: [
    { neck: 52, mouth: 48 },
    { neck: 46, mouth: 42 },
    { neck: 42, mouth: 38 },
    { neck: 44, mouth: 39 },
  ],
};

export function DrawnPet({ species, stage, neck, face, head, outfit, still = false, hatching = false }: Props) {
  if (stage === 0) {
    return (
      <span className="critter egg" aria-hidden="true">
        <span className="critter-shadow" />
        <img src={petLayer(species, 'egg')} alt="" draggable={false} />
      </span>
    );
  }
  const age = PET_AGES[stage - 1];
  const pivot = PIVOTS[species][stage - 1];
  const layer = (name: string, className = '') => (
    <img className={className} src={petLayer(species, `${age}-${name}`)} alt="" draggable={false} />
  );
  return (
    <span
      className={`critter${still ? ' still' : ''}${hatching ? ' hatching' : ''}`}
      style={{ '--neck': `${pivot.neck}%`, '--mouth': `${pivot.mouth}%` } as CSSProperties}
      aria-hidden="true"
    >
      <span className="critter-shadow" />
      <span className="critter-all">
        {/* Behind everything, so a hat covers it. */}
        {stage === 4 && <img src={petLayer(species, 'halo')} alt="" draggable={false} />}
        {layer('tail', 'critter-tail')}
        <span className="critter-trunk">
          {layer('body')}
          {outfit && layer(outfit)}
          {neck && layer(neck)}
        </span>
        <span className="critter-head">
          {layer('head')}
          {!still && layer('blink', 'critter-lids')}
          {face && layer(face)}
          {head && layer(head)}
        </span>
      </span>
      {hatching && <img className="critter-shell" src={petLayer(species, 'cracked')} alt="" draggable={false} />}
      {!still && (
        <span className="critter-crumbs">
          <i />
          <i />
          <i />
          <i />
          <i />
        </span>
      )}
    </span>
  );
}
