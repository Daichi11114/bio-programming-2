SELECT variant.var_id, gene.gene_id
FROM gene
INNER JOIN variant ON gene.chrom = variant.chrom
AND variant.pos  BETWEEN gene.start_pos AND gene.end_pos;

