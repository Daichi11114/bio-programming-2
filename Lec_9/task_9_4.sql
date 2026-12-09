SELECT expression.tpm, sample.tissue, sample.disease
FROM sample
INNER JOIN expression
ON sample.sample_id = expression.sample_id
WHERE expression.gene_id = 'G1'